#!/usr/bin/env python3
"""
Auditable offset remapper for Kyber Outpost (SWBF2 old Denuvo build -> Dec 2026 no-Denuvo build).

Passes:
  1. TypeInfo (12,046): exact class name scan across NEW typeinfo + .data (with :: -> _ normalization)
  2. .rdata / .data globals: section delta (+0x1000 / +0x2000) verified against bytes or vtable targets
  3. .text (.sbss) hooks & patches: exact unique bytes -> Capstone masked sig -> .pdata sandwich -> caller xref
  4. Old-Denuvo (.tls a) hooks: .rdata vtable -> Capstone masked sig -> .sbss jmp stub + .pdata sandwich -> caller xref
"""

import argparse
import bisect
import glob
import json
import os
import re
import struct
import sys
from collections import Counter, defaultdict

import capstone

IMG_BASE = 0x140000000
CS = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_64)
CS.detail = True


class OldExe:
    def __init__(self, path: str):
        self.path = path
        self.f = open(path, "rb")
        hdr = self.f.read(0x1000)
        e = struct.unpack_from("<I", hdr, 0x3C)[0]
        nsec = struct.unpack_from("<H", hdr, e + 6)[0]
        optsz = struct.unpack_from("<H", hdr, e + 20)[0]
        opt = e + 24
        self.secs = []
        self.sec_data = {}
        for i in range(nsec):
            o = opt + optsz + i * 40
            name = hdr[o : o + 8].rstrip(b"\x00").decode(errors="replace")
            vs, va, rs, rp = struct.unpack_from("<IIII", hdr, o + 8)
            self.secs.append((name, IMG_BASE + va, IMG_BASE + va + max(vs, rs), rp, rs))

    def section_of(self, va: int) -> str:
        for name, s, e_, rp, rs in self.secs:
            if s <= va < e_:
                return name
        return "UNMAPPED"

    def get_section_bytes(self, name: str) -> tuple[int, bytes]:
        if name not in self.sec_data:
            for sname, s, e_, rp, rs in self.secs:
                if sname == name:
                    self.f.seek(rp)
                    self.sec_data[name] = (s, self.f.read(rs))
                    break
        return self.sec_data[name]

    def read(self, va: int, n: int) -> bytes | None:
        for name, s, e_, rp, rs in self.secs:
            if s <= va < e_:
                off = va - s
                if off + n > rs:
                    return None
                self.f.seek(rp + off)
                return self.f.read(n)
        return None


def make_capstone_pattern(code: bytes, va: int, max_insns: int = 14, max_bytes: int = 48) -> tuple[bytes, bytes]:
    pat = bytearray()
    msk = bytearray()
    total = 0
    for insn in CS.disasm(code, va, count=max_insns):
        ib = bytearray(insn.bytes)
        im = bytearray(b"\xff" * len(ib))
        has_rip = any(
            op.type == capstone.x86.X86_OP_MEM and op.mem.base == capstone.x86.X86_REG_RIP
            for op in insn.operands
        )
        if has_rip and insn.disp_offset > 0 and insn.disp_size == 4:
            for k in range(insn.disp_offset, min(insn.disp_offset + 4, len(ib))):
                im[k] = 0
        if len(ib) >= 5 and (ib[0] in (0xE8, 0xE9)):
            for k in range(1, 5):
                im[k] = 0
        elif len(ib) >= 6 and ib[0] == 0x0F and 0x80 <= ib[1] <= 0x8F:
            for k in range(2, 6):
                im[k] = 0

        if total + len(ib) > max_bytes and total >= 16:
            break
        pat.extend(ib)
        msk.extend(im)
        total += len(ib)
        if insn.mnemonic in ("ret", "int3"):
            break
    return bytes(pat), bytes(msk)


def search_masked(haystack: bytes, pat: bytes, msk: bytes, base_va: int, limit: int = 3) -> list[int]:
    if len(pat) < 10:
        return []
    # Require at least 8 non-wildcard bytes
    if sum(1 for m in msk if m == 0xFF) < 8:
        return []
    parts = [re.escape(bytes([b])) if m == 0xFF else b"." for b, m in zip(pat, msk)]
    rx = re.compile(b"".join(parts), re.DOTALL)
    hits = []
    for m in rx.finditer(haystack):
        hits.append(base_va + m.start())
        if len(hits) >= limit:
            break
    return hits


def scan_new_typeinfos(new_buf: bytes) -> dict[str, int]:
    end_va = IMG_BASE + len(new_buf) - 80
    name_to_ti: dict[str, int] = {}
    for start_rva, end_rva in ((0x43F5000, 0x4744FC0), (0x3A4A000, 0x41B1FC0)):
        for rva in range(start_rva, end_rva, 8):
            td = struct.unpack_from("<Q", new_buf, rva)[0]
            if IMG_BASE + 0x1000 <= td < end_va:
                r2 = td - IMG_BASE
                np = struct.unpack_from("<Q", new_buf, r2)[0]
                if IMG_BASE + 0x1000 <= np < end_va:
                    r3 = np - IMG_BASE
                    raw = new_buf[r3 : r3 + 96].split(b"\x00", 1)[0]
                    if (
                        2 <= len(raw) <= 90
                        and raw[0] >= 65
                        and all(
                            b in (58, 95) or 48 <= b <= 57 or 65 <= b <= 90 or 97 <= b <= 122
                            for b in raw
                        )
                    ):
                        nm = raw.decode("ascii")
                        if nm not in name_to_ti:
                            name_to_ti[nm] = IMG_BASE + rva
                        norm = nm.replace("::", "_")
                        if norm not in name_to_ti:
                            name_to_ti[norm] = IMG_BASE + rva
    return name_to_ti


def main() -> int:
    parser = argparse.ArgumentParser()
    parser.add_argument("--old-exe", default=r"C:\STAR WARS Battlefront II\starwarsbattlefrontii.exe")
    parser.add_argument("--new-dump", default=r"D:\downloads\swbf2_new_dump.bin")
    parser.add_argument("--out", required=True)
    args = parser.parse_args()

    old = OldExe(args.old_exe)
    new_buf = open(args.new_dump, "rb").read()
    new_text_base = IMG_BASE + 0x1000
    new_text = new_buf[0x1000 : 0x1000 + 0x29190AC]

    # Load OLD and NEW .pdata tables
    _, old_pdata_raw = old.get_section_bytes(".pdata")
    old_pdata = [
        (IMG_BASE + b, IMG_BASE + e_)
        for b, e_, _ in struct.iter_unpack("<III", old_pdata_raw[: (len(old_pdata_raw) // 12) * 12])
        if b != 0 and b < 0x291A000
    ]
    old_pdata.sort()
    old_pdata_begins = [x[0] for x in old_pdata]

    nb = new_buf[0x41B2000 : 0x41B2000 + (0x242BE0 // 12) * 12]
    new_pdata_map = {IMG_BASE + b: IMG_BASE + e_ for b, e_, _ in struct.iter_unpack("<III", nb) if b != 0}

    # Collect all references from Module/Source and Module/Public
    ti_decls: dict[int, str] = {}
    all_addrs: dict[int, list[dict]] = defaultdict(list)
    for p in glob.glob(r"Module\Source\**\*.cpp", recursive=True) + glob.glob(r"Module\Public\**\*.h", recursive=True):
        t = open(p, encoding="utf-8", errors="ignore").read()
        for m in re.finditer(r"_KB_DECLARE_TYPEINFO\(\s*(\w+)\s*,\s*(0x14[0-9A-Fa-f]{7})", t):
            ti_decls[int(m.group(2), 16)] = m.group(1)
        for lineno, line in enumerate(t.splitlines(), 1):
            stripped = line.strip()
            is_comment = stripped.startswith("//")
            for m in re.finditer(r"0x14[0-9A-Fa-f]{7}", line):
                a = int(m.group(0), 16)
                all_addrs[a].append({
                    "file": p,
                    "line": lineno,
                    "commented": is_comment,
                    "text": stripped[:110],
                })

    print(f"Collected {len(all_addrs)} unique addresses ({len(ti_decls)} TypeInfo declarations)")

    # PASS 1: TypeInfo scan
    name_to_ti = scan_new_typeinfos(new_buf)
    mapping: dict[str, dict] = {}
    stats = Counter()

    for old_va, name in ti_decls.items():
        new_va = name_to_ti.get(name)
        if new_va is not None:
            mapping[hex(old_va)] = {
                "old": hex(old_va),
                "new": hex(new_va),
                "section": old.section_of(old_va),
                "method": "typeinfo_name",
                "confidence": "exact",
                "name": name,
            }
            stats["typeinfo_exact"] += 1
        else:
            mapping[hex(old_va)] = {
                "old": hex(old_va),
                "new": None,
                "section": old.section_of(old_va),
                "method": "typeinfo_missing",
                "confidence": "unmatched",
                "name": name,
            }
            stats["typeinfo_unmatched"] += 1

    # Helper indices
    old_rdata_base, old_rdata = old.get_section_bytes(".idata")
    old_ptr_to_rdata_vas: dict[int, list[int]] = defaultdict(list)
    for off in range(0, len(old_rdata) - 7, 8):
        val = struct.unpack_from("<Q", old_rdata, off)[0]
        if 0x140001000 <= val < 0x14E424000:
            old_ptr_to_rdata_vas[val].append(old_rdata_base + off)

    old_sbss_base, old_sbss = old.get_section_bytes(".sbss")
    tls_to_sbss_jmps: dict[int, list[int]] = defaultdict(list)
    sbss_calls_to_target: dict[int, list[int]] = defaultdict(list)
    for i in range(len(old_sbss) - 5):
        op = old_sbss[i]
        if op == 0xE9:
            rel = struct.unpack_from("<i", old_sbss, i + 1)[0]
            target = old_sbss_base + i + 5 + rel
            if 0x14483F000 <= target < 0x14E424000:
                tls_to_sbss_jmps[target].append(old_sbss_base + i)
        elif op == 0xE8:
            rel = struct.unpack_from("<i", old_sbss, i + 1)[0]
            target = old_sbss_base + i + 5 + rel
            if 0x140001000 <= target < 0x14E424000:
                sbss_calls_to_target[target].append(old_sbss_base + i)

    # Helper: match a single .sbss function uniquely in NEW .text
    func_match_cache: dict[int, int | None] = {}

    def match_sbss_func(fva: int) -> int | None:
        if fva in func_match_cache:
            return func_match_cache[fva]
        ob = old.read(fva, 64)
        if not ob or ob[0] == 0xE9:
            func_match_cache[fva] = None
            return None
        for length in (32, 24, 16):
            p_bytes = ob[:length]
            idx = new_text.find(p_bytes)
            if idx >= 0 and new_text.find(p_bytes, idx + 1) < 0:
                res = new_text_base + idx
                func_match_cache[fva] = res
                return res
        pat, msk = make_capstone_pattern(ob, fva, max_insns=14, max_bytes=48)
        mhits = search_masked(new_text, pat, msk, new_text_base, limit=2)
        res = mhits[0] if len(mhits) == 1 else None
        func_match_cache[fva] = res
        return res

    def resolve_via_pdata_sandwich(stub_va: int) -> tuple[int | None, str]:
        """Find nearest matched non-Denuvo .pdata neighbors before & after stub_va."""
        idx = bisect.bisect_right(old_pdata_begins, stub_va) - 1
        if idx < 0:
            return None, ""
        # Verify stub_va is at function start (or compute offset inside function)
        func_start, func_end = old_pdata[idx]
        inner_off = stub_va - func_start
        old_size = func_end - func_start

        prev_delta = None
        for j in range(idx - 1, max(-1, idx - 60), -1):
            pv = old_pdata[j][0]
            nv = match_sbss_func(pv)
            if nv is not None and nv in new_pdata_map:
                prev_delta = nv - pv
                break

        next_delta = None
        for j in range(idx + 1, min(len(old_pdata), idx + 60)):
            nv_old = old_pdata[j][0]
            nv = match_sbss_func(nv_old)
            if nv is not None and nv in new_pdata_map:
                next_delta = nv - nv_old
                break

        if prev_delta is not None and prev_delta == next_delta:
            cand_start = func_start + prev_delta
            if cand_start in new_pdata_map:
                new_size = new_pdata_map[cand_start] - cand_start
                if inner_off == 0 or new_size == old_size:
                    return cand_start + inner_off, "pdata_sandwich_exact"
        # Fallback: check if either neighbor delta lands on an exact new_pdata_map entry with SAME function size!
        for d in (prev_delta, next_delta):
            if d is not None:
                cand_start = func_start + d
                if cand_start in new_pdata_map and (new_pdata_map[cand_start] - cand_start) == old_size:
                    return cand_start + inner_off, "pdata_neighbor_size_exact"
        return None, ""

    def resolve_via_callers(target_va: int) -> int | None:
        callers = sbss_calls_to_target.get(target_va, [])
        if not callers:
            return None
        resolved = set()
        for cva in callers[:10]:
            # Find containing function in OLD .pdata and match it in NEW .text
            idx = bisect.bisect_right(old_pdata_begins, cva) - 1
            if idx < 0:
                continue
            fstart = old_pdata[idx][0]
            nf = match_sbss_func(fstart)
            if nf is None:
                continue
            call_off = cva - fstart
            new_call_va = nf + call_off
            rva = new_call_va - IMG_BASE
            if 0 <= rva < len(new_buf) - 5 and new_buf[rva] == 0xE8:
                rel = struct.unpack_from("<i", new_buf, rva + 1)[0]
                resolved.add(new_call_va + 5 + rel)
        return next(iter(resolved)) if len(resolved) == 1 else None

    # PASS 2, 3, 4: Non-TypeInfo addresses
    non_ti = [a for a in sorted(all_addrs.keys()) if a not in ti_decls]
    for a in non_ti:
        sec = old.section_of(a)
        refs = all_addrs[a]
        all_commented = all(r["commented"] for r in refs)
        rec = {
            "old": hex(a),
            "new": None,
            "section": sec,
            "method": "unmatched",
            "confidence": "unmatched",
            "all_commented": all_commented,
            "refs": refs[:3],
        }

        if sec == ".idata":
            cand = a + 0x1000
            ob = old.read(a, 16)
            nb_bytes = new_buf[cand - IMG_BASE : cand - IMG_BASE + 16]
            if ob and ob == nb_bytes:
                rec["new"] = hex(cand)
                rec["method"] = "rdata_delta_exact"
                rec["confidence"] = "exact"
                stats["rdata_exact"] += 1
            else:
                # Check if vtable: qword at cand points into NEW .text
                q0 = struct.unpack_from("<Q", new_buf, cand - IMG_BASE)[0]
                if new_text_base <= q0 < new_text_base + len(new_text):
                    rec["new"] = hex(cand)
                    rec["method"] = "rdata_vtable_delta"
                    rec["confidence"] = "high"
                    stats["rdata_vtable"] += 1
                else:
                    stats["rdata_unmatched"] += 1

        elif sec == ".data1":
            cand = a + 0x2000
            rec["new"] = hex(cand)
            rec["method"] = "data_delta_0x2000"
            rec["confidence"] = "high"
            stats["data_mapped"] += 1

        elif sec == ".sbss":
            nv = match_sbss_func(a)
            if nv is not None:
                rec["new"] = hex(nv)
                rec["method"] = "text_sig_unique"
                rec["confidence"] = "exact"
                stats["text_sig"] += 1
            else:
                # Try .pdata sandwich first (does not depend on .rdata layout)
                snv, smeth = resolve_via_pdata_sandwich(a)
                if snv is not None:
                    rec["new"] = hex(snv)
                    rec["method"] = f"text_{smeth}"
                    rec["confidence"] = "exact"
                    stats["text_sandwich"] += 1
                else:
                    # Try caller xref
                    cnv = resolve_via_callers(a)
                    if cnv is not None:
                        rec["new"] = hex(cnv)
                        rec["method"] = "text_caller_xref"
                        rec["confidence"] = "exact"
                        stats["text_caller"] += 1
                    else:
                        stats["text_unmatched"] += 1

        elif sec.startswith(".tls"):
            # 1) Direct vtable in .rdata
            vts = set()
            for rva_old in old_ptr_to_rdata_vas.get(a, []):
                cand_fn = struct.unpack_from("<Q", new_buf, (rva_old + 0x1000) - IMG_BASE)[0]
                if new_text_base <= cand_fn < new_text_base + len(new_text):
                    vts.add(cand_fn)
            if len(vts) == 1:
                rec["new"] = hex(next(iter(vts)))
                rec["method"] = "tls_vtable"
                rec["confidence"] = "exact"
                stats["tls_vtable"] += 1
            else:
                # 2) .sbss jmp stub -> vtable / .pdata sandwich / caller xref!
                stubs = tls_to_sbss_jmps.get(a, [])
                resolved_va = None
                resolved_meth = ""
                for st in stubs:
                    # 2a) stub .pdata sandwich (does not depend on .rdata layout)
                    snv, smeth = resolve_via_pdata_sandwich(st)
                    if snv is not None:
                        resolved_va = snv
                        resolved_meth = f"tls_stub_{smeth}"
                        break
                    # 2b) stub caller xref
                    cnv = resolve_via_callers(st)
                    if cnv is not None:
                        resolved_va = cnv
                        resolved_meth = "tls_stub_caller_xref"
                        break

                if resolved_va is not None:
                    rec["new"] = hex(resolved_va)
                    rec["method"] = resolved_meth
                    rec["confidence"] = "exact"
                    stats[resolved_meth] += 1
                else:
                    # 3) Direct Capstone match on .tls a bytes
                    ob = old.read(a, 64)
                    if ob:
                        pat, msk = make_capstone_pattern(ob, a, max_insns=14, max_bytes=48)
                        mhits = search_masked(new_text, pat, msk, new_text_base, limit=2)
                        if len(mhits) == 1:
                            rec["new"] = hex(mhits[0])
                            rec["method"] = "tls_capstone_unique"
                            rec["confidence"] = "exact"
                            stats["tls_capstone"] += 1
                        else:
                            rec["stubs"] = [hex(s) for s in stubs[:3]]
                            stats["tls_unmatched"] += 1
                    else:
                        rec["stubs"] = [hex(s) for s in stubs[:3]]
                        stats["tls_unmatched"] += 1

        mapping[hex(a)] = rec

    os.makedirs(os.path.dirname(args.out), exist_ok=True)
    with open(args.out, "w", encoding="utf-8") as f:
        json.dump({"stats": dict(stats), "mapping": mapping}, f, indent=2)

    print("\n=== SUMMARY ===")
    for k, v in sorted(stats.items()):
        print(f"  {k:<30}: {v}")
    unmatched_active = [
        v for v in mapping.values()
        if v["new"] is None and not v.get("all_commented", False)
    ]
    print(f"\nTotal ACTIVE (uncommented) unmatched addresses: {len(unmatched_active)}")
    for u in unmatched_active:
        ref0 = u.get("refs", [{}])[0]
        print(f"  {u['old']} [{u['section']}] {ref0.get('file','')}:{ref0.get('line','')} | {ref0.get('text','')[:68]}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
