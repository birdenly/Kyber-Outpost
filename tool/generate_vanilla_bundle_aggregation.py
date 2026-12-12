#!/usr/bin/env python3
"""
Generate VanillaBundleAggregation.kb for Kyber Outpost directly from a
STAR WARS Battlefront II (2017) installation's Data/ and Patch/ files.

Format matches Module/Source/ModLoader/BundleMerger.cpp::LoadVanillaEntries().
"""

import argparse
import bisect
import os
import struct
import sys
import time
from collections import OrderedDict


def read_7bit_int(data: bytes, pos: int) -> tuple[int, int]:
    result = 0
    shift = 0
    while True:
        b = data[pos]
        pos += 1
        result |= (b & 0x7F) << shift
        if (b & 0x80) == 0:
            return result, pos
        shift += 7


def read_cstr(data: bytes, pos: int) -> tuple[str, int]:
    end = data.index(b"\x00", pos)
    return data[pos:end].decode("utf-8", errors="replace"), end + 1


def parse_dbobject(data: bytes, pos: int) -> tuple[str | None, object, int]:
    flags = data[pos]
    pos += 1
    db_type = flags & 0x1F
    if db_type == 0:
        return None, None, pos

    name = ""
    if (flags & 0x80) == 0:
        name, pos = read_cstr(data, pos)

    if db_type == 1:  # List
        size, pos = read_7bit_int(data, pos)
        end = pos + size
        items = []
        while pos < end:
            sub_name, sub_val, pos = parse_dbobject(data, pos)
            if sub_name is None and sub_val is None:
                break
            items.append(sub_val)
        return name, items, end
    elif db_type == 2:  # Object
        size, pos = read_7bit_int(data, pos)
        end = pos + size
        obj = {}
        while pos < end:
            sub_name, sub_val, pos = parse_dbobject(data, pos)
            if sub_name is None and sub_val is None:
                break
            obj[sub_name] = sub_val
        return name, obj, end
    elif db_type == 6:  # Boolean
        return name, data[pos] == 1, pos + 1
    elif db_type == 7:  # String
        size, pos = read_7bit_int(data, pos)
        raw = data[pos : pos + size]
        return name, raw.rstrip(b"\x00").decode("utf-8", errors="replace"), pos + size
    elif db_type == 8:  # Int32
        return name, struct.unpack_from("<I", data, pos)[0], pos + 4
    elif db_type == 9:  # Int64
        return name, struct.unpack_from("<Q", data, pos)[0], pos + 8
    elif db_type == 11:  # Float
        return name, struct.unpack_from("<f", data, pos)[0], pos + 4
    elif db_type == 12:  # Double
        return name, struct.unpack_from("<d", data, pos)[0], pos + 8
    elif db_type == 15:  # Guid (16 bytes)
        return name, data[pos : pos + 16], pos + 16
    elif db_type == 16:  # Sha1 (20 bytes)
        return name, data[pos : pos + 20], pos + 20
    elif db_type == 19:  # ByteArray
        size, pos = read_7bit_int(data, pos)
        return name, data[pos : pos + size], pos + size
    else:
        raise ValueError(f"Unsupported DbType {db_type} at offset {pos - 1}")


def format_frosty_be_guid(raw16: bytes) -> str:
    a, b, c = struct.unpack_from(">IHH", raw16, 0)
    d = raw16[8:10].hex()
    e = raw16[10:16].hex()
    return f"{a:08x}-{b:04x}-{c:04x}-{d}-{e}"


class CasReader:
    def __init__(self, game_dir: str, catalogs: list[str], overlay_dir: str | None = None):
        self.game_dir = game_dir
        self.overlay_dir = overlay_dir
        self.catalogs = catalogs
        self.handles: dict[int, object] = {}

    def resolve_rel(self, rel: str) -> str:
        if self.overlay_dir:
            ov = os.path.join(self.overlay_dir, rel)
            if os.path.isfile(ov):
                return ov
        return os.path.join(self.game_dir, rel)

    def _resolve_path(self, file_ref: int) -> str:
        cat_idx = (file_ref >> 12) - 1
        is_patch = (file_ref >> 8) & 1
        cas_num = (file_ref & 0xFF) + 1
        base_sub = "Patch" if is_patch else "Data"
        rel = os.path.join(base_sub, self.catalogs[cat_idx].replace("/", os.sep), f"cas_{cas_num:02d}.cas")
        return self.resolve_rel(rel)

    def read(self, file_ref: int, offset: int, size: int) -> bytes:
        f = self.handles.get(file_ref)
        if f is None:
            path = self._resolve_path(file_ref)
            f = open(path, "rb")
            self.handles[file_ref] = f
        f.seek(offset)
        return f.read(size)

    def close(self) -> None:
        for f in self.handles.values():
            f.close()
        self.handles.clear()


def load_cas_catalogs(cas: CasReader, catalogs: list[str]) -> dict[bytes, list[tuple[int, int, int]]]:
    sha1_map: dict[bytes, list[tuple[int, int, int]]] = {}
    for is_patch, sub in ((1, "Patch"), (0, "Data")):
        for cat_idx, cat_name in enumerate(catalogs):
            rel = os.path.join(sub, cat_name.replace("/", os.sep), "cas.cat")
            path = cas.resolve_rel(rel)
            if not os.path.isfile(path):
                continue
            d = open(path, "rb").read()
            nyan = d.find(b"NyanNyanNyanNyan")
            if nyan < 0:
                continue
            entry_count = struct.unpack_from("<I", d, nyan + 16)[0]
            base = nyan + 16 + 24
            cat_prefix = ((cat_idx + 1) << 12) | (is_patch << 8)
            for sha, off, sz, _u2, cas_num in struct.iter_unpack("<20s4I", d[base : base + entry_count * 36]):
                loc = (cat_prefix | (cas_num - 1), off, sz)
                lst = sha1_map.get(sha)
                if lst is None:
                    sha1_map[sha] = [loc]
                else:
                    lst.append(loc)
    return sha1_map


def parse_layout_toc(toc_path: str) -> tuple[list[str], tuple[int, int, int]]:
    data = open(toc_path, "rb").read()
    magic = struct.unpack_from(">I", data, 0)[0]
    if magic != 0x00D1CE01:
        raise ValueError(f"Unexpected layout.toc magic: 0x{magic:08x}")
    _, root, _ = parse_dbobject(data, 556)
    install_chunks = root["installManifest"]["installChunks"]
    catalogs = [chunk["installBundle"].lower() for chunk in install_chunks if "installBundle" in chunk]
    manifest = root["manifest"]
    manifest_loc = (manifest["file"], manifest["offset"], manifest["size"])
    return catalogs, manifest_loc


def generate(game_dir: str, output_path: str, overlay_dir: str | None = None) -> dict:
    t0 = time.time()
    toc_path = os.path.join(overlay_dir, "Data", "layout.toc") if (
        overlay_dir and os.path.isfile(os.path.join(overlay_dir, "Data", "layout.toc"))
    ) else os.path.join(game_dir, "Data", "layout.toc")

    catalogs, (m_file, m_off, m_size) = parse_layout_toc(toc_path)
    cas = CasReader(game_dir, catalogs, overlay_dir=overlay_dir)

    try:
        sha1_map = load_cas_catalogs(cas, catalogs)
        print(f"Loaded {len(sha1_map):,} SHA1 entries from {len(catalogs)} catalogs in {time.time() - t0:.2f}s")

        m_data = cas.read(m_file, m_off, m_size)
        file_count, bundle_count, chunks_count = struct.unpack_from("<iii", m_data, 0)
        print(
            f"Loaded layout manifest: files={file_count} bundles={bundle_count} chunks={chunks_count}"
        )

        files_offset = 12
        bundles_offset = files_offset + file_count * 16
        file_infos = list(struct.iter_unpack("<iIq", m_data[files_offset:bundles_offset]))

        bundle_records = []
        ebx_map: OrderedDict[str, list] = OrderedDict()
        res_map: OrderedDict[str, list] = OrderedDict()
        chunk_map: OrderedDict[str, list] = OrderedDict()
        missing_sha1 = 0

        for b_idx in range(bundle_count):
            b_hash, start_idx, count, _, _ = struct.unpack_from("<Iiiii", m_data, bundles_offset + b_idx * 20)
            manifest_ranges = file_infos[start_idx : start_idx + count]
            mf_info = manifest_ranges[0]
            mf_file, mf_off, mf_size = mf_info
            bm = cas.read(mf_file, mf_off, mf_size)[4:]

            magic = struct.unpack_from(">I", bm, 0)[0] ^ 0x7065636D
            if magic != 0xED1CEDB8:
                raise ValueError(f"Bundle {b_idx} (0x{b_hash:08x}) invalid manifest magic 0x{magic:08x}")

            total_cnt, ebx_cnt, res_cnt, chk_cnt, str_off, meta_off, meta_size = struct.unpack_from(
                ">7I", bm, 4
            )
            pos = 32

            # Index bundle's NativeLayoutManifest ranges by file_ref using bisect for O(log N) lookup
            ranges_by_file: dict[int, tuple[list[int], list[int]]] = {}
            tmp_ranges: dict[int, list[tuple[int, int]]] = {}
            for rf, ro, rs in manifest_ranges[1:]:
                tmp_ranges.setdefault(rf, []).append((ro, ro + rs))
            for rf, rlist in tmp_ranges.items():
                rlist.sort()
                ranges_by_file[rf] = ([r[0] for r in rlist], [r[1] for r in rlist])

            # Read SHA1s and resolve each to (file_ref, offset, size) from cas.cat
            # For range-sliced chunks (where NativeLayoutManifest stores a sub-range
            # inside the full cas.cat entry), use the exact sub-range from manifest_ranges.
            b_files = [mf_info]
            chunk_start_idx = ebx_cnt + res_cnt
            for item_i in range(total_cnt):
                sha = bm[pos : pos + 20]
                pos += 20
                locs = sha1_map.get(sha)
                if not locs:
                    missing_sha1 += 1
                    loc = (0, 0, 0)
                else:
                    loc = locs[0]
                    is_chunk = item_i >= chunk_start_idx
                    for cand in locs:
                        c_entry = ranges_by_file.get(cand[0])
                        if c_entry is not None:
                            starts, ends = c_entry
                            co = cand[1]
                            ce = co + cand[2]
                            # Case 1: cand lies inside a coalesced manifest range
                            idx = bisect.bisect_right(starts, co) - 1
                            if idx >= 0 and co < ends[idx]:
                                loc = cand
                                break
                            # Case 2: range-sliced chunk where manifest range starts inside cand
                            if is_chunk:
                                idx2 = bisect.bisect_left(starts, co)
                                if idx2 < len(starts) and co <= starts[idx2] < ce:
                                    loc = (cand[0], starts[idx2], min(ends[idx2], ce) - starts[idx2])
                                    break
                b_files.append(loc)

            bundle_records.append((b_hash, ebx_cnt, res_cnt, chk_cnt, b_files))

            # EBX entries
            for i in range(ebx_cnt):
                name_off, orig_sz = struct.unpack_from(">II", bm, pos)
                pos += 8
                name, _ = read_cstr(bm, str_off + name_off)
                f_idx = 1 + i
                f_info = b_files[f_idx]
                rec = ebx_map.get(name)
                if rec is None:
                    ebx_map[name] = [orig_sz, f_info, [(b_hash, f_idx)]]
                else:
                    rec[2].append((b_hash, f_idx))

            # RES entries
            res_names_sizes = []
            for i in range(res_cnt):
                name_off, orig_sz = struct.unpack_from(">II", bm, pos)
                pos += 8
                name, _ = read_cstr(bm, str_off + name_off)
                res_names_sizes.append((name, orig_sz))

            res_types = struct.unpack_from(f">{res_cnt}I", bm, pos) if res_cnt else ()
            pos += res_cnt * 4

            res_metas = [bm[pos + i * 16 : pos + (i + 1) * 16] for i in range(res_cnt)]
            pos += res_cnt * 16

            res_rids = struct.unpack_from(f">{res_cnt}Q", bm, pos) if res_cnt else ()
            pos += res_cnt * 8

            for i in range(res_cnt):
                name, orig_sz = res_names_sizes[i]
                f_idx = 1 + ebx_cnt + i
                f_info = b_files[f_idx]
                rec = res_map.get(name)
                if rec is None:
                    res_map[name] = [orig_sz, res_types[i], res_metas[i], res_rids[i], f_info, [(b_hash, f_idx)]]
                else:
                    rec[5].append((b_hash, f_idx))

            # Chunk entries
            chunk_entries = []
            for i in range(chk_cnt):
                guid_str = format_frosty_be_guid(bm[pos : pos + 16])
                log_off, log_sz = struct.unpack_from(">II", bm, pos + 16)
                pos += 24
                chunk_entries.append((guid_str, log_off, log_sz))

            # Chunk meta (h32, firstMip)
            chunk_meta_list = None
            if meta_size > 0:
                _, meta_obj, _ = parse_dbobject(bm, meta_off)
                if isinstance(meta_obj, list):
                    chunk_meta_list = meta_obj
                elif isinstance(meta_obj, dict) and "chunkMeta" in meta_obj:
                    chunk_meta_list = meta_obj["chunkMeta"]

            for i, (guid_str, log_off, log_sz) in enumerate(chunk_entries):
                h32 = 0
                first_mip = 0xFFFFFFFFFFFFFFFF
                if chunk_meta_list is not None and i < len(chunk_meta_list):
                    cm = chunk_meta_list[i]
                    if isinstance(cm, dict):
                        h32 = cm.get("h32", 0) & 0xFFFFFFFF
                        meta_sub = cm.get("meta")
                        if isinstance(meta_sub, dict) and "firstMip" in meta_sub:
                            fm = meta_sub["firstMip"]
                            first_mip = fm & 0xFFFFFFFFFFFFFFFF if fm < 0x80000000 else (fm - 0x100000000) & 0xFFFFFFFFFFFFFFFF
                f_idx = 1 + ebx_cnt + res_cnt + i
                f_info = b_files[f_idx]
                orig_sz = log_sz
                rec = chunk_map.get(guid_str)
                if rec is None:
                    chunk_map[guid_str] = [f_info, log_off, log_sz, orig_sz, h32, first_mip, [(b_hash, f_idx)]]
                else:
                    rec[6].append((b_hash, f_idx))

        print(
            f"Parsed in {time.time() - t0:.2f}s: bundles={len(bundle_records)} "
            f"ebx={len(ebx_map)} res={len(res_map)} chunks={len(chunk_map)} missing_sha1={missing_sha1}"
        )

        t1 = time.time()
        out = bytearray()
        out += struct.pack(">II", 0x77778888, len(catalogs))
        for cat in catalogs:
            out += cat.encode("utf-8") + b"\x00"

        out += struct.pack(">I", len(bundle_records))
        for b_hash, ebx_cnt, res_cnt, chk_cnt, b_files in bundle_records:
            out += struct.pack(">5I", b_hash, ebx_cnt, res_cnt, chk_cnt, len(b_files))
            for f_ref, f_off, f_sz in b_files:
                out += struct.pack(">3Q", f_ref & 0xFFFFFFFF, f_off, f_sz)

        out += struct.pack(">I", len(ebx_map))
        for name, (orig_sz, (f_ref, f_off, f_sz), boffs) in ebx_map.items():
            out += name.encode("utf-8") + b"\x00"
            out += struct.pack(">4QI", orig_sz, f_ref & 0xFFFFFFFF, f_off, f_sz, len(boffs))
            for bh, fi in boffs:
                out += struct.pack(">II", bh, fi)

        out += struct.pack(">I", len(res_map))
        for name, (orig_sz, rtype, rmeta, rid, (f_ref, f_off, f_sz), boffs) in res_map.items():
            out += name.encode("utf-8") + b"\x00"
            out += struct.pack(">2Q", orig_sz, rtype)
            out += rmeta
            out += struct.pack(">4QI", rid, f_ref & 0xFFFFFFFF, f_off, f_sz, len(boffs))
            for bh, fi in boffs:
                out += struct.pack(">II", bh, fi)

        out += struct.pack(">I", len(chunk_map))
        for guid_str, ((f_ref, f_off, f_sz), log_off, log_sz, orig_sz, h32, fmip, boffs) in chunk_map.items():
            out += guid_str.encode("utf-8") + b"\x00"
            out += struct.pack(
                ">6QIQI",
                f_ref & 0xFFFFFFFF,
                f_off,
                f_sz,
                log_off,
                log_sz,
                orig_sz,
                h32,
                fmip,
                len(boffs),
            )
            for bh, fi in boffs:
                out += struct.pack(">II", bh, fi)

        with open(output_path, "wb") as f:
            f.write(out)

        print(f"Wrote {output_path} ({len(out):,} bytes) in {time.time() - t1:.2f}s")
        return {
            "file_count": file_count,
            "bundle_count": len(bundle_records),
            "ebx_count": len(ebx_map),
            "res_count": len(res_map),
            "chunk_count": len(chunk_map),
            "missing_sha1": missing_sha1,
            "size": len(out),
        }
    finally:
        cas.close()


def main() -> int:
    parser = argparse.ArgumentParser(description="Generate VanillaBundleAggregation.kb from SWBF2 game files.")
    parser.add_argument("game_dir", help="Path to STAR WARS Battlefront II directory")
    parser.add_argument("output", help="Output path for VanillaBundleAggregation.kb")
    parser.add_argument("--overlay", help="Optional overlay directory (e.g. backup of old Patch/Data files)")
    args = parser.parse_args()
    generate(args.game_dir, args.output, overlay_dir=args.overlay)
    return 0


if __name__ == "__main__":
    sys.exit(main())
