// Ported from Launcher/lib/features/lan/services/lan_discovery_service.dart
// for Kyber Outpost CLI dedicated server support.
import 'dart:async';
import 'dart:convert';
import 'dart:io';

import 'package:kyber/kyber.dart';
import 'package:mason_logger/mason_logger.dart';

/// UDP LAN discovery broadcaster compatible with the Launcher's
/// `LanDiscoveryService` protocol (`KYBER_OUTPOST_LAN_V1` /
/// `KYBER_OUTPOST_DISCOVER_V1` on UDP 25201).
class CliLanDiscoveryBroadcaster {
  CliLanDiscoveryBroadcaster({Logger? logger}) : _logger = logger ?? Logger();

  static const int kDiscoveryPort = 25201;
  static const String kAnnounceMagic = 'KYBER_OUTPOST_LAN_V1';
  static const String kProbeMagic = 'KYBER_OUTPOST_DISCOVER_V1';
  static const Duration _kBroadcastInterval = Duration(seconds: 3);

  final Logger _logger;

  RawDatagramSocket? _socket;
  Timer? _broadcastTimer;
  Map<String, dynamic>? _hostedPayload;
  int _boundPort = kDiscoveryPort;

  bool get isBroadcasting => _hostedPayload != null && _socket != null;

  int get boundPort => _boundPort;

  Future<void> startBroadcasting({
    required String serverId,
    required String name,
    required String description,
    required String creator,
    required bool requiresPassword,
    required int maxPlayers,
    required LevelSetup levelSetup,
    required List<ServerMod> mods,
    required int gamePort,
    required int httpPort,
    int discoveryPort = kDiscoveryPort,
  }) async {
    if (_socket == null) {
      try {
        _socket = await RawDatagramSocket.bind(
          InternetAddress.anyIPv4,
          discoveryPort,
        );
        _socket!.broadcastEnabled = true;
        _boundPort = _socket!.port;
        _socket!.listen(_onSocketEvent);
        _logger.info(
          'LAN UDP discovery broadcasting on 0.0.0.0:$_boundPort',
        );
      } catch (e) {
        _logger.warn('Failed to bind LAN UDP discovery socket: $e');
        return;
      }
    }

    _hostedPayload = <String, dynamic>{
      'magic': kAnnounceMagic,
      'id': serverId,
      'name': name,
      'description': description,
      'creator': creator,
      'port': gamePort,
      'httpPort': httpPort,
      'requiresPassword': requiresPassword,
      'maxPlayers': maxPlayers,
      'playerCount': 0,
      'map': levelSetup.map,
      'mode': levelSetup.mode,
      'mapName': levelSetup.mapName,
      'modeName': levelSetup.modeName,
      'mods': <Map<String, dynamic>>[
        for (var i = 0; i < mods.length; i++)
          <String, dynamic>{
            'index': i,
            'name': mods[i].name,
            'version': mods[i].version,
            'fileSize': mods[i].fileSize.toInt(),
            'link': mods[i].link,
          },
      ],
    };

    _broadcastTimer?.cancel();
    _sendBroadcastPacket(_hostedPayload!);
    _broadcastTimer = Timer.periodic(_kBroadcastInterval, (_) {
      final payload = _hostedPayload;
      if (payload != null) {
        _sendBroadcastPacket(payload);
      }
    });
  }

  void updateHostedState(ServerState state) {
    final payload = _hostedPayload;
    if (payload == null) {
      return;
    }

    final nextMap =
        state.levelSetup.map.isNotEmpty ? state.levelSetup.map : payload['map'];
    final nextMode = state.levelSetup.mode.isNotEmpty
        ? state.levelSetup.mode
        : payload['mode'];
    final changed = payload['playerCount'] != state.playerList.length ||
        payload['map'] != nextMap ||
        payload['mode'] != nextMode;

    payload['playerCount'] = state.playerList.length;
    payload['map'] = nextMap;
    payload['mode'] = nextMode;

    if (changed) {
      _sendBroadcastPacket(payload);
    }
  }

  Future<void> stop() async {
    _broadcastTimer?.cancel();
    _broadcastTimer = null;
    _hostedPayload = null;
    _socket?.close();
    _socket = null;
  }

  void _onSocketEvent(RawSocketEvent event) {
    if (event != RawSocketEvent.read || _socket == null) {
      return;
    }

    final datagram = _socket!.receive();
    if (datagram == null) {
      return;
    }

    try {
      final message = utf8.decode(datagram.data, allowMalformed: true);
      final decoded = jsonDecode(message);
      if (decoded is! Map<String, dynamic>) {
        return;
      }

      if (decoded['magic'] == kProbeMagic && _hostedPayload != null) {
        final bytes = utf8.encode(jsonEncode(_hostedPayload));
        _socket?.send(bytes, datagram.address, datagram.port);
      }
    } catch (e) {
      _logger.detail('Ignored malformed LAN discovery packet: $e');
    }
  }

  void _sendBroadcastPacket(Map<String, dynamic> payload) {
    final socket = _socket;
    if (socket == null) {
      return;
    }

    final bytes = utf8.encode(jsonEncode(payload));
    try {
      socket.send(
        bytes,
        InternetAddress('255.255.255.255'),
        _boundPort,
      );
    } catch (_) {}

    unawaited(_sendSubnetBroadcasts(socket, bytes));
  }

  Future<void> _sendSubnetBroadcasts(
    RawDatagramSocket socket,
    List<int> bytes,
  ) async {
    try {
      final interfaces = await NetworkInterface.list(
        type: InternetAddressType.IPv4,
      );
      for (final iface in interfaces) {
        for (final addr in iface.addresses) {
          final raw = addr.rawAddress;
          if (raw.length == 4 && raw[0] != 127) {
            final subnetBroadcast = InternetAddress(
              '${raw[0]}.${raw[1]}.${raw[2]}.255',
            );
            try {
              socket.send(bytes, subnetBroadcast, _boundPort);
            } catch (_) {}
          }
        }
      }
    } catch (_) {}
  }
}
