import 'dart:io';
import 'dart:typed_data';

enum GameExecutableStatus {
  supported,
  notUnwrapped,
  unsupportedVersion,
  notFound,
}

class GameExecutableCheckResult {
  const GameExecutableCheckResult({
    required this.status,
    this.executablePath,
    this.timeDateStamp,
    this.sizeOfImage,
    this.importsAnadius64 = false,
  });

  final GameExecutableStatus status;
  final String? executablePath;
  final int? timeDateStamp;
  final int? sizeOfImage;
  final bool importsAnadius64;
}

class GameExecutableValidator {
  /// Expected PE header values for the Dec 2026 no-Denuvo STAR WARS Battlefront II build.
  static const int expectedTimeDateStamp = 0x6B0D9AD5;
  static const int expectedSizeOfImage = 0x04977000;

  static GameExecutableCheckResult inspectFile(String executablePath) {
    final file = File(executablePath);
    if (!file.existsSync()) {
      return GameExecutableCheckResult(
        status: GameExecutableStatus.notFound,
        executablePath: executablePath,
      );
    }

    RandomAccessFile? raf;
    try {
      raf = file.openSync();
      final fileLength = raf.lengthSync();
      if (fileLength < 0x100) {
        return GameExecutableCheckResult(
          status: GameExecutableStatus.unsupportedVersion,
          executablePath: executablePath,
        );
      }

      final dosHeader = _readAt(raf, 0, 0x40);
      if (dosHeader == null || dosHeader[0] != 0x4D || dosHeader[1] != 0x5A) {
        return GameExecutableCheckResult(
          status: GameExecutableStatus.unsupportedVersion,
          executablePath: executablePath,
        );
      }

      final peOffset = ByteData.sublistView(dosHeader).getUint32(0x3C, Endian.little);
      final peHeader = _readAt(raf, peOffset, 24);
      if (peHeader == null ||
          peHeader[0] != 0x50 ||
          peHeader[1] != 0x45 ||
          peHeader[2] != 0x00 ||
          peHeader[3] != 0x00) {
        return GameExecutableCheckResult(
          status: GameExecutableStatus.unsupportedVersion,
          executablePath: executablePath,
        );
      }

      final coff = ByteData.sublistView(peHeader);
      final numberOfSections = coff.getUint16(6, Endian.little);
      final timeDateStamp = coff.getUint32(8, Endian.little);
      final sizeOfOptionalHeader = coff.getUint16(20, Endian.little);
      if (sizeOfOptionalHeader < 128) {
        return GameExecutableCheckResult(
          status: GameExecutableStatus.unsupportedVersion,
          executablePath: executablePath,
          timeDateStamp: timeDateStamp,
        );
      }

      final optOffset = peOffset + 24;
      final optBytes = _readAt(raf, optOffset, sizeOfOptionalHeader);
      if (optBytes == null) {
        return GameExecutableCheckResult(
          status: GameExecutableStatus.unsupportedVersion,
          executablePath: executablePath,
          timeDateStamp: timeDateStamp,
        );
      }

      final opt = ByteData.sublistView(optBytes);
      final magic = opt.getUint16(0, Endian.little);
      if (magic != 0x20B) {
        // Not PE32+ (x64)
        return GameExecutableCheckResult(
          status: GameExecutableStatus.unsupportedVersion,
          executablePath: executablePath,
          timeDateStamp: timeDateStamp,
        );
      }

      final sizeOfImage = opt.getUint32(56, Endian.little);
      final importDirRva = opt.getUint32(120, Endian.little);
      final importDirSize = opt.getUint32(124, Endian.little);

      final sectionsOffset = optOffset + sizeOfOptionalHeader;
      final sectionsBytes = _readAt(raf, sectionsOffset, numberOfSections * 40);
      final sections = <_PeSection>[];
      if (sectionsBytes != null) {
        final secData = ByteData.sublistView(sectionsBytes);
        for (var i = 0; i < numberOfSections; i++) {
          final base = i * 40;
          sections.add(
            _PeSection(
              virtualSize: secData.getUint32(base + 8, Endian.little),
              virtualAddress: secData.getUint32(base + 12, Endian.little),
              rawSize: secData.getUint32(base + 16, Endian.little),
              rawPointer: secData.getUint32(base + 20, Endian.little),
            ),
          );
        }
      }

      final importsAnadius64 = _hasImport(
        raf,
        sections,
        importDirRva,
        importDirSize,
        'anadius64',
      );

      if (timeDateStamp != expectedTimeDateStamp ||
          sizeOfImage != expectedSizeOfImage) {
        return GameExecutableCheckResult(
          status: GameExecutableStatus.unsupportedVersion,
          executablePath: executablePath,
          timeDateStamp: timeDateStamp,
          sizeOfImage: sizeOfImage,
          importsAnadius64: importsAnadius64,
        );
      }

      if (!importsAnadius64) {
        return GameExecutableCheckResult(
          status: GameExecutableStatus.notUnwrapped,
          executablePath: executablePath,
          timeDateStamp: timeDateStamp,
          sizeOfImage: sizeOfImage,
          importsAnadius64: false,
        );
      }

      return GameExecutableCheckResult(
        status: GameExecutableStatus.supported,
        executablePath: executablePath,
        timeDateStamp: timeDateStamp,
        sizeOfImage: sizeOfImage,
        importsAnadius64: true,
      );
    } catch (_) {
      return GameExecutableCheckResult(
        status: GameExecutableStatus.unsupportedVersion,
        executablePath: executablePath,
      );
    } finally {
      raf?.closeSync();
    }
  }

  static bool _hasImport(
    RandomAccessFile raf,
    List<_PeSection> sections,
    int importDirRva,
    int importDirSize,
    String targetPrefix,
  ) {
    if (importDirRva == 0 || importDirSize < 20) return false;
    final importFileOffset = _rvaToOffset(sections, importDirRva);
    if (importFileOffset == null) return false;

    final maxEntries = (importDirSize ~/ 20).clamp(1, 512);
    final tableBytes = _readAt(raf, importFileOffset, maxEntries * 20);
    if (tableBytes == null) return false;
    final table = ByteData.sublistView(tableBytes);

    final needle = targetPrefix.toLowerCase();
    for (var i = 0; i < maxEntries; i++) {
      final base = i * 20;
      final originalFirstThunk = table.getUint32(base, Endian.little);
      final nameRva = table.getUint32(base + 12, Endian.little);
      final firstThunk = table.getUint32(base + 16, Endian.little);
      if (originalFirstThunk == 0 && nameRva == 0 && firstThunk == 0) {
        break;
      }
      if (nameRva == 0) continue;
      final nameOffset = _rvaToOffset(sections, nameRva);
      if (nameOffset == null) continue;
      final nameBytes = _readAt(raf, nameOffset, 64);
      if (nameBytes == null) continue;
      final zeroIdx = nameBytes.indexOf(0);
      final slice = zeroIdx >= 0 ? nameBytes.sublist(0, zeroIdx) : nameBytes;
      final dllName = String.fromCharCodes(slice).toLowerCase();
      if (dllName == needle || dllName == '$needle.dll') {
        return true;
      }
    }
    return false;
  }

  static int? _rvaToOffset(List<_PeSection> sections, int rva) {
    for (final s in sections) {
      final span = s.virtualSize > s.rawSize ? s.virtualSize : s.rawSize;
      if (rva >= s.virtualAddress && rva < s.virtualAddress + span) {
        return s.rawPointer + (rva - s.virtualAddress);
      }
    }
    return null;
  }

  static Uint8List? _readAt(RandomAccessFile raf, int offset, int length) {
    if (offset < 0 || length <= 0) return null;
    final fileLength = raf.lengthSync();
    if (offset >= fileLength) return null;
    final toRead = (offset + length > fileLength) ? (fileLength - offset) : length;
    if (toRead <= 0) return null;
    raf.setPositionSync(offset);
    return raf.readSync(toRead);
  }
}

class _PeSection {
  const _PeSection({
    required this.virtualSize,
    required this.virtualAddress,
    required this.rawSize,
    required this.rawPointer,
  });

  final int virtualSize;
  final int virtualAddress;
  final int rawSize;
  final int rawPointer;
}
