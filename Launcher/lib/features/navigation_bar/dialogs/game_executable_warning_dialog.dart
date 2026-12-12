import 'package:fluent_ui/fluent_ui.dart';
import 'package:kyber_launcher/core/config/colors.dart';
import 'package:kyber_launcher/features/navigation_bar/helper/game_executable_validator.dart';
import 'package:kyber_launcher/shared/ui/buttons/button.dart';
import 'package:kyber_launcher/shared/ui/dialog/kyber_dialog.dart';
import 'package:url_launcher/url_launcher_string.dart';

class GameExecutableWarningDialog extends StatelessWidget {
  const GameExecutableWarningDialog({
    required this.result,
    super.key,
  });

  static const String readmeUrl =
      'https://github.com/birdenly/Kyber-Outpost#how-to-play';

  final GameExecutableCheckResult result;

  bool get _isNotUnwrapped =>
      result.status == GameExecutableStatus.notUnwrapped;

  @override
  Widget build(BuildContext context) {
    final title = _isNotUnwrapped
        ? 'GAME NOT UNWRAPPED'
        : 'UNSUPPORTED GAME VERSION';

    return KyberContentDialog(
      title: Text(title),
      constraints: const BoxConstraints(maxWidth: 620, maxHeight: 380),
      content: Column(
        crossAxisAlignment: CrossAxisAlignment.start,
        mainAxisSize: MainAxisSize.min,
        children: [
          if (_isNotUnwrapped) ...[
            const Text(
              'STAR WARS Battlefront II has not been unwrapped yet.',
              style: TextStyle(
                color: kWhiteColor,
                fontSize: 15,
                fontWeight: FontWeight.w600,
              ),
            ),
            const SizedBox(height: 12),
            const Text(
              'Run setup_outpost.bat in your game folder before launching. Follow the step-by-step instructions in the README to finish setup.',
              style: TextStyle(
                color: kWhiteColor1,
                fontSize: 14,
                height: 1.4,
              ),
            ),
          ] else ...[
            const Text(
              'The detected starwarsbattlefrontii.exe does not match the supported game version.',
              style: TextStyle(
                color: kWhiteColor,
                fontSize: 15,
                fontWeight: FontWeight.w600,
              ),
            ),
            const SizedBox(height: 12),
            const Text(
              'This build of Kyber Outpost targets the updated Dec 2026 STAR WARS Battlefront II executable. Any other version will not work.',
              style: TextStyle(
                color: kWhiteColor1,
                fontSize: 14,
                height: 1.4,
              ),
            ),
            const SizedBox(height: 12),
            const Text(
              'Follow the step-by-step instructions in the README to finish setup.',
              style: TextStyle(
                color: kWhiteColor1,
                fontSize: 14,
                height: 1.4,
              ),
            ),
          ],
          if (result.executablePath != null) ...[
            const SizedBox(height: 16),
            Container(
              width: double.infinity,
              padding: const EdgeInsets.symmetric(horizontal: 10, vertical: 8),
              decoration: BoxDecoration(
                color: Colors.black.withValues(alpha: 0.35),
                border: Border.all(color: decoColor),
                borderRadius: BorderRadius.circular(4),
              ),
              child: Text(
                result.executablePath!,
                style: const TextStyle(
                  color: kInactiveColor,
                  fontSize: 12,
                  fontFamily: 'monospace',
                ),
                overflow: TextOverflow.ellipsis,
                maxLines: 2,
              ),
            ),
          ],
        ],
      ),
      actions: [
        KyberButton(
          text: 'OPEN README',
          onPressed: () => launchUrlString(readmeUrl),
        ),
        KyberButton(
          text: 'CLOSE',
          onPressed: () => Navigator.of(context).pop(),
        ),
      ],
    );
  }
}
