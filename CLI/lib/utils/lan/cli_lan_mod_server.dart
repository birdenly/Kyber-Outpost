// Ported from Launcher/lib/features/lan/services/lan_mod_server_service.dart
// for Kyber Outpost CLI dedicated server support.
import 'dart:async';
import 'dart:convert';
import 'dart:io';

import 'package:kyber/kyber.dart';
import 'package:kyber_collection/kyber_collection.dart';
import 'package:mason_logger/mason_logger.dart';
import 'package:path/path.dart' as p;

class CliLanHostedModEntry {
  const CliLanHostedModEntry({
    required this.index,
    required this.name,
    required this.version,
    required this.filename,
    required this.filePath,
    required this.fileSize,
    required this.link,
  });

  final int index;
  final String name;
  final String version;
  final String filename;
  final String filePath;
  final int fileSize;
  final String link;

  Map<String, dynamic> toJson() => <String, dynamic>{
    'index': index,
    'name': name,
    'version': version,
    'filename': filename,
    'fileSize': fileSize,
    'link': link,
  };
}

/// Lightweight LAN HTTP server compatible with the Launcher's
/// `LanModServerService` protocol (`/lan/info`, `/lan/mods/:index/*`,
/// `/lan/mods/by-name/*`).
class CliLanModServer {
  CliLanModServer({Logger? logger}) : _logger = logger ?? Logger();

  static const int kDefaultPort = 25202;
  static const int _maxConcurrentDownloads = 2;
  static const Duration _downloadQueueTimeout = Duration(seconds: 30);

  final Logger _logger;

  HttpServer? _server;
  int _activePort = kDefaultPort;
  int _activeDownloads = 0;
  final List<Completer<void>> _downloadWaitQueue = <Completer<void>>[];

  final List<CliLanHostedModEntry> _allowedMods = <CliLanHostedModEntry>[];
  Map<String, dynamic> _hostedServerMetadata = <String, dynamic>{};

  bool get isRunning => _server != null;

  int get port => _activePort;

  List<CliLanHostedModEntry> get allowedMods => List.unmodifiable(_allowedMods);

  Future<void> start({int preferredPort = kDefaultPort}) async {
    if (_server != null) {
      return;
    }

    try {
      _server = await HttpServer.bind(
        InternetAddress.anyIPv4,
        preferredPort,
        shared: true,
      );
      _activePort = _server!.port;
    } catch (e) {
      _logger.warn(
        'Failed to bind LAN HTTP mod server on port $preferredPort, '
        'binding ephemeral port: $e',
      );
      _server = await HttpServer.bind(
        InternetAddress.anyIPv4,
        0,
        shared: true,
      );
      _activePort = _server!.port;
    }

    _logger.info('LAN HTTP mod server listening on 0.0.0.0:$_activePort');
    unawaited(_serveLoop(_server!));
  }

  Future<void> stop() async {
    _allowedMods.clear();
    _hostedServerMetadata = <String, dynamic>{};
    await _server?.close(force: true);
    _server = null;
  }

  Future<void> configureHostedServer({
    required String serverId,
    required String serverName,
    required String description,
    required String creator,
    required bool requiresPassword,
    required int maxPlayers,
    required LevelSetup levelSetup,
    required List<FrostyMod> orderedMods,
    required int gamePort,
    int preferredHttpPort = kDefaultPort,
    String? basePath,
  }) async {
    await start(preferredPort: preferredHttpPort);

    _allowedMods.clear();
    final normalizedBase =
        basePath != null && basePath.isNotEmpty ? p.normalize(basePath) : null;

    for (final mod in orderedMods) {
      if (mod.isCollection) {
        continue;
      }

      final fullPath = normalizedBase != null
          ? p.normalize(p.join(normalizedBase, mod.filename))
          : p.normalize(mod.filename);

      if (normalizedBase != null && !p.isWithin(normalizedBase, fullPath)) {
        _logger.warn('Skipping mod outside base path: $fullPath');
        continue;
      }

      final file = File(fullPath);
      if (!file.existsSync()) {
        continue;
      }

      final safeFilename = p.basename(fullPath);
      if (!safeFilename.toLowerCase().endsWith('.fbmod')) {
        continue;
      }

      _allowedMods.add(
        CliLanHostedModEntry(
          index: _allowedMods.length,
          name: mod.details.name,
          version: mod.details.version,
          filename: safeFilename,
          filePath: fullPath,
          fileSize: file.lengthSync(),
          link: mod.details.link ?? '',
        ),
      );
    }

    _hostedServerMetadata = <String, dynamic>{
      'id': serverId,
      'name': serverName,
      'description': description,
      'creator': creator,
      'port': gamePort,
      'httpPort': _activePort,
      'requiresPassword': requiresPassword,
      'maxPlayers': maxPlayers,
      'playerCount': 0,
      'players': <String>[],
      'map': levelSetup.map,
      'mode': levelSetup.mode,
      'mapName': levelSetup.mapName,
      'modeName': levelSetup.modeName,
      'mods': _allowedMods.map((m) => m.toJson()).toList(),
    };

    _logger.info(
      'Configured LAN HTTP mod allowlist with '
      '${_allowedMods.length} .fbmod files',
    );
  }

  void updateHostedState(ServerState state) {
    if (_hostedServerMetadata.isEmpty) {
      return;
    }

    _hostedServerMetadata['playerCount'] = state.playerList.length;
    _hostedServerMetadata['players'] =
        state.playerList.map((player) => player.name).toList();
    if (state.levelSetup.map.isNotEmpty) {
      _hostedServerMetadata['map'] = state.levelSetup.map;
    }
    if (state.levelSetup.mode.isNotEmpty) {
      _hostedServerMetadata['mode'] = state.levelSetup.mode;
    }
  }

  Future<void> _serveLoop(HttpServer server) async {
    await for (final request in server) {
      unawaited(_handleRequest(request));
    }
  }

  Future<bool> _acquireDownloadSlot() async {
    if (_activeDownloads < _maxConcurrentDownloads) {
      _activeDownloads++;
      return true;
    }

    final completer = Completer<void>();
    _downloadWaitQueue.add(completer);
    try {
      await completer.future.timeout(_downloadQueueTimeout);
      return true;
    } on TimeoutException {
      _downloadWaitQueue.remove(completer);
      return false;
    }
  }

  void _releaseDownloadSlot() {
    if (_downloadWaitQueue.isNotEmpty) {
      final next = _downloadWaitQueue.removeAt(0);
      next.complete();
      return;
    }

    if (_activeDownloads > 0) {
      _activeDownloads--;
    }
  }

  Future<void> _handleRequest(HttpRequest request) async {
    final response = request.response;
    try {
      if (request.method != 'GET' && request.method != 'HEAD') {
        response.statusCode = HttpStatus.methodNotAllowed;
        await response.close();
        return;
      }

      final pathSegments = request.uri.pathSegments;
      if (pathSegments.length == 2 &&
          pathSegments[0] == 'lan' &&
          pathSegments[1] == 'info') {
        response.headers.contentType = ContentType.json;
        final payload = _hostedServerMetadata.isNotEmpty
            ? _hostedServerMetadata
            : <String, dynamic>{
                'httpPort': _activePort,
                'mods': _allowedMods.map((m) => m.toJson()).toList(),
              };
        response.write(jsonEncode(payload));
        await response.close();
        return;
      }

      if (pathSegments.length >= 3 &&
          pathSegments[0] == 'lan' &&
          pathSegments[1] == 'mods') {
        CliLanHostedModEntry? entry;

        if (pathSegments[2] == 'by-name') {
          final name = request.uri.queryParameters['name'];
          final version = request.uri.queryParameters['version'];
          if (name != null) {
            for (final candidate in _allowedMods) {
              if (candidate.name == name &&
                  (version == null ||
                      version.isEmpty ||
                      candidate.version == version)) {
                entry = candidate;
                break;
              }
            }
          }
        } else {
          final index = int.tryParse(pathSegments[2]);
          if (index != null && index >= 0 && index < _allowedMods.length) {
            entry = _allowedMods[index];
          }
        }

        if (entry == null) {
          response
            ..statusCode = HttpStatus.notFound
            ..write('Mod not in LAN allowlist');
          await response.close();
          return;
        }

        await _streamModFile(request, entry);
        return;
      }

      response.statusCode = HttpStatus.notFound;
      await response.close();
    } catch (e) {
      _logger.warn('Error handling LAN HTTP request: $e');
      try {
        response.statusCode = HttpStatus.internalServerError;
        await response.close();
      } catch (_) {}
    }
  }

  Future<void> _streamModFile(
    HttpRequest request,
    CliLanHostedModEntry entry,
  ) async {
    final response = request.response;
    final file = File(entry.filePath);
    if (!file.existsSync()) {
      response.statusCode = HttpStatus.notFound;
      await response.close();
      return;
    }

    final totalLength = file.lengthSync();
    var start = 0;
    var end = totalLength - 1;
    var isPartial = false;

    final rangeHeader = request.headers.value(HttpHeaders.rangeHeader);
    if (rangeHeader != null && rangeHeader.startsWith('bytes=')) {
      final parts = rangeHeader.substring(6).split('-');
      if (parts.isNotEmpty) {
        final parsedStart = int.tryParse(parts[0]);
        final parsedEnd = parts.length > 1 ? int.tryParse(parts[1]) : null;
        if (parsedStart != null &&
            parsedStart >= 0 &&
            parsedStart < totalLength) {
          start = parsedStart;
          if (parsedEnd != null &&
              parsedEnd >= start &&
              parsedEnd < totalLength) {
            end = parsedEnd;
          }
          isPartial = true;
        }
      }
    }

    final contentLength = (end - start) + 1;
    final safeHeaderFilename = entry.filename.replaceAll('"', '');
    response.statusCode = isPartial ? HttpStatus.partialContent : HttpStatus.ok;
    response.headers
      ..set(HttpHeaders.contentTypeHeader, 'application/octet-stream')
      ..set(HttpHeaders.acceptRangesHeader, 'bytes')
      ..set(
        'Content-Disposition',
        'attachment; filename="$safeHeaderFilename"',
      )
      ..contentLength = contentLength;

    if (isPartial) {
      response.headers.set(
        HttpHeaders.contentRangeHeader,
        'bytes $start-$end/$totalLength',
      );
    }

    if (request.method == 'HEAD') {
      await response.close();
      return;
    }

    final acquired = await _acquireDownloadSlot();
    if (!acquired) {
      response.statusCode = HttpStatus.serviceUnavailable;
      response.headers.set(HttpHeaders.retryAfterHeader, '10');
      response.write('LAN mod server busy, try again shortly');
      await response.close();
      return;
    }

    try {
      await response.addStream(file.openRead(start, end + 1));
      await response.close();
    } on HttpException catch (e) {
      _logger.detail('LAN mod download interrupted for ${entry.filename}: $e');
    } on SocketException catch (e) {
      _logger.detail('LAN mod socket closed for ${entry.filename}: $e');
    } finally {
      _releaseDownloadSlot();
    }
  }
}
