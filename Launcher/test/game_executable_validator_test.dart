import 'dart:io';
import 'dart:typed_data';

import 'package:kyber_launcher/features/navigation_bar/helper/game_executable_validator.dart';

void _expectEq(Object? actual, Object? expected, String label) {
  if (actual != expected) {
    throw StateError('$label: expected $expected, got $actual');
  }
}

Uint8List _buildMinimalPe64({
  required int timeDateStamp,
  required int sizeOfImage,
  String? importDllName,
}) {
  final buf = Uint8List(0x600);
  final bd = ByteData.sublistView(buf);

  // DOS header
  buf[0] = 0x4D; // M
  buf[1] = 0x5A; // Z
  bd.setUint32(0x3C, 0x80, Endian.little);

  // PE signature + COFF header at 0x80
  buf[0x80] = 0x50; // P
  buf[0x81] = 0x45; // E
  bd.setUint16(0x80 + 6, 1, Endian.little); // NumberOfSections
  bd.setUint32(0x80 + 8, timeDateStamp, Endian.little);
  bd.setUint16(0x80 + 20, 0xF0, Endian.little); // SizeOfOptionalHeader

  // Optional Header (PE32+) at 0x98
  const opt = 0x98;
  bd.setUint16(opt, 0x20B, Endian.little);
  bd.setUint32(opt + 56, sizeOfImage, Endian.little);
  if (importDllName != null) {
    bd.setUint32(opt + 120, 0x1000, Endian.little); // ImportDir RVA
    bd.setUint32(opt + 124, 40, Endian.little); // ImportDir Size
  }

  // Section header #0 at 0x98 + 0xF0 = 0x188
  const sec = 0x188;
  bd.setUint32(sec + 8, 0x400, Endian.little); // VirtualSize
  bd.setUint32(sec + 12, 0x1000, Endian.little); // VirtualAddress
  bd.setUint32(sec + 16, 0x400, Endian.little); // RawSize
  bd.setUint32(sec + 20, 0x200, Endian.little); // RawPointer

  if (importDllName != null) {
    // IMAGE_IMPORT_DESCRIPTOR at file offset 0x200 (RVA 0x1000)
    bd.setUint32(0x200 + 12, 0x1040, Endian.little); // Name RVA -> offset 0x240
    bd.setUint32(0x200 + 16, 0x1080, Endian.little); // FirstThunk
    final nameBytes = importDllName.codeUnits;
    for (var i = 0; i < nameBytes.length; i++) {
      buf[0x240 + i] = nameBytes[i];
    }
    buf[0x240 + nameBytes.length] = 0;
  }

  return buf;
}

void main() {
  final tmp = Directory.systemTemp.createTempSync('kyber_pe_test_');
  try {
    final missing = '${tmp.path}${Platform.pathSeparator}missing.exe';
    _expectEq(
      GameExecutableValidator.inspectFile(missing).status,
      GameExecutableStatus.notFound,
      'missing file',
    );

    final supportedPath = '${tmp.path}${Platform.pathSeparator}supported.exe';
    File(supportedPath).writeAsBytesSync(
      _buildMinimalPe64(
        timeDateStamp: GameExecutableValidator.expectedTimeDateStamp,
        sizeOfImage: GameExecutableValidator.expectedSizeOfImage,
        importDllName: 'anadius64',
      ),
    );
    final supported = GameExecutableValidator.inspectFile(supportedPath);
    _expectEq(supported.status, GameExecutableStatus.supported, 'supported status');
    _expectEq(supported.importsAnadius64, true, 'supported importsAnadius64');

    final notUnwrappedPath =
        '${tmp.path}${Platform.pathSeparator}original_ea.exe';
    File(notUnwrappedPath).writeAsBytesSync(
      _buildMinimalPe64(
        timeDateStamp: GameExecutableValidator.expectedTimeDateStamp,
        sizeOfImage: GameExecutableValidator.expectedSizeOfImage,
        importDllName: 'KERNEL32.dll',
      ),
    );
    final notUnwrapped = GameExecutableValidator.inspectFile(notUnwrappedPath);
    _expectEq(
      notUnwrapped.status,
      GameExecutableStatus.notUnwrapped,
      'notUnwrapped status',
    );
    _expectEq(
      notUnwrapped.importsAnadius64,
      false,
      'notUnwrapped importsAnadius64',
    );

    final oldDenuvoPath = '${tmp.path}${Platform.pathSeparator}old_denuvo.exe';
    File(oldDenuvoPath).writeAsBytesSync(
      _buildMinimalPe64(
        timeDateStamp: 0x614AF6B8,
        sizeOfImage: 0x0E45C000,
        importDllName: 'anadius64',
      ),
    );
    final oldDenuvo = GameExecutableValidator.inspectFile(oldDenuvoPath);
    _expectEq(
      oldDenuvo.status,
      GameExecutableStatus.unsupportedVersion,
      'oldDenuvo status',
    );

    stdout.writeln('All GameExecutableValidator tests passed!');
  } finally {
    tmp.deleteSync(recursive: true);
  }
}
