<h1 align="center">Kyber Outpost</h1>
<h4 align="center">Kyber Outpost is an Open-Source Private Server tool fully under LAN for STAR WARS™ Battlefront™ II (2017).</h4>
<p align="center">
  <a href="https://www.youtube.com/watch?v=l2NHgabpnXg">Jedha, Kyber, Erso</a>
</p>

------

> [!IMPORTANT]
> **This project is made strictly for LAN use. Its objective is NOT to update, improve, replace, or compete with KYBER in any way, shape, or form. All credit and recognition for the original work go to the creators/maintainers and contributors of KYBER:**
>
> **Creators / Maintainers:**
> - [Liam (@7reax)](https://github.com/7reax): API, CLI, Launcher, Packages, Proxy
> - [Magix (@MagixGames)](https://github.com/MagixGames): Module
>
> **Contributors:**
> - [ArmchairDevelopers/Kyber Contributors](https://github.com/ArmchairDevelopers/Kyber/graphs/contributors)
>
> <a href="https://github.com/ArmchairDevelopers/Kyber/graphs/contributors">
>   <img src="https://contrib.rocks/image?repo=ArmchairDevelopers/Kyber" />
> </a>
>
> **If you encounter any issues, please do not contact them — this project is not theirs to maintain or support.**

------

## Overview

**Kyber Outpost** is a fully LAN version of [Kyber](https://github.com/ArmchairDevelopers/Kyber). It uses a combination of **3rd party software** + Kyber to launch the game and lets you host or join matches on the same network. Besides downloading mods, nothing in the launcher requires internet. Kyber Outpost targets the latest updated (no-Denuvo) build of STAR WARS Battlefront II from the [EA Store](https://www.ea.com/games/starwars/star-wars-battlefront-2), everything was tested with it.

Kyber Outpost adds these features to the original Kyber workflow:

- **LAN server discovery:** find rooms on your network or connect to the host's local IP address.
- **Local player profiles:** choose a nickname in the Launcher at the start or by clicking on your username top right.
- **LAN mod sharing:** synchronize the host's selected mods over the local network. This mean one player can download the mods and transfer to others instead of, for example, downloading 4x.
- **Portable installation:** runs Kyber Outpost directly from the game folder, with automatic detection of the adjacent executable.
- **Standalone local launch:** start games without an EA account, download the game once from one store (EA/Epic/Steam) and enjoy complete LAN gaming.

Matches use your local network. Internet is only needed for installing/updating the game from the downloaded store and downloading new mods.

## Screenshots/Video/Kofi

Click the image below to go to a yt tutorial. All screenshots are multiple instances (using my a nucleus handler, which was made with no AI) on one PC connecting with LAN.

[![Playlist](https://img.youtube.com/vi/On6zUHOXADA/0.jpg)](https://www.youtube.com/watch?v=On6zUHOXADA)


https://ko-fi.com/birden. No perks or help will be given to this, Ko-fi is actually for different non-AI projects I do.

### Screenshots

![Screenshot 4](assets/prints/star4.png)
![Screenshot 5](assets/prints/star5.png)
![Screenshot 6](assets/prints/star6.png)

More screenshots are available in the [screenshots folder](assets/prints/).

## How to play

Repeat setup on each computer that will join the match.

### 1. Install the game

1. Install **STAR WARS Battlefront II (2017)** and make sure it is updated to the latest (no-Denuvo) version.
2. Close the game and any store launcher before continuing.

### 2. Install Outpost

Extract the **complete Windows release package** into the game folder, beside `starwarsbattlefrontii.exe`. Keep all included DLLs and folders. For example:

```text
C:\Program Files\EA Games\STAR WARS Battlefront II
```

Merge the release's `data` folder with the game's existing `Data` folder, preserving the game files.

Obtain these tools separately and place them in the same folder:

- Origin Unwrapper: `origin_unwrapper.exe` and its supplied support files.
- Origin emulator: the offline **`anadius64.dll`**.

Both tools are by **anadius** and are obtained separately. Links will not be given here, find it in a certain Steam Underground Community

### 3. Prepare the game

1. Close the game and Outpost. Make sure the original, updated `starwarsbattlefrontii.exe` is in the game folder.
2. Run **[setup_outpost.bat](tool/setup_outpost.bat)** from that folder.
3. Wait for **Setup complete**. After the Unwrapper succeeds, the BAT saves the original as `starwarsbattlefrontii.exe.backup` and replaces the game executable with the prepared output, keeping the name **`starwarsbattlefrontii.exe`** so Kyber Outpost recognizes it.

Your folder should now contain the prepared game executable, `anadius64.dll`, and the complete Outpost package:

```text
STAR WARS Battlefront II\
|-- starwarsbattlefrontii.exe
|-- starwarsbattlefrontii.exe.backup
|-- anadius64.dll
|-- kyber_launcher.exe
|-- Kyber.dll
|-- rust_lib.dll
|-- other release DLLs
|-- setup_outpost.bat
|-- Data\
'-- Patch\
...
```

To restore the original game, close the game and Outpost, move/remove the prepared executable out of the folder, and rename `starwarsbattlefrontii.exe.backup` to `starwarsbattlefrontii.exe`.

### 4. Choose your player name

Open **kyber_launcher.exe**. In the **Local Player** step, choose your nickname and save it to continue to the optional Nexus Mods setup. You can change your name later by clicking at your username top right.

Names must be different within a room and contain 1 to 16 characters. Close the game before changing your name.

The Launcher creates or completes **`anadius.cfg`** when starting the game.

Existing language settings and custom options are preserved. To select an installed language before the first launch, you can create this minimal `anadius.cfg`:

```text
"Config2"
{
    "Game"
    {
        "Language" "en_US"
    }
}
```

### 5. Game Setup

1. Connect all players to the same Ethernet or Wi-Fi network.
2. Allow the game and Launcher through Windows Firewall on your **Private** network. A [.ps1](tool/allow_lan_firewall.ps1) will be included in release, if you would like to run that way.
3. Host a Match with whatever cofig you want. Keep the host's Launcher open during the match so other players can find the room and receive its information and mods.
4. Joining: On another computer, open **HOME**, refresh the server list, and select the host's room.

If the room does not appear, use **DIRECT IP** with the host's local IPv4 address and game port, for example `192.168.1.50:25200`.

## Virtual LAN

For players on different networks, Outpost accepts Radmin VPN (`26.x.x.x`), Hamachi (`25.x.x.x`), and VPNs using private IPv4 addresses or `100.64.0.0/10`. Join the same virtual network and use **DIRECT IP** with the host's VPN address, for example `26.10.20.30:25200`. Automatic room discovery depends on the VPN's broadcast support.

Allow the game and Launcher through the VPN adapter's firewall. The [firewall helper](tool/allow_lan_firewall.ps1) includes these address ranges. Virtual LAN gameplay has not yet been tested between two computers.

## Dedicated Server (CLI)

You can host a dedicated server without running the game client or Launcher using **`cli\kyber_cli.exe start_server`**:

```text
cli\kyber_cli.exe start_server --server-name "My LAN Server" --mode Mode1 --map S6_2/Geonosis_02/Levels/Geonosis_02/Geonosis_02 --max-players 40
```

This starts `starwarsbattlefrontii.exe` in dedicated server mode (`KYBER_DEDICATED_SERVER=1`) listening on **UDP 25200**. It skips the Launcher UI and client rendering, and exposes the server console (use `--hide-console` to hide it).

See [DEDICATED_SERVER.md](DEDICATED_SERVER.md) for all options and the full list of modes and maps.

## Mods

Downloading mods directly from the in-app browser requires a NexusMods account. **Other LAN players do not need a NexusMods account**, the host shares the required `.fbmod` files directly over the local network to other players if they dont have the mod.

### NexusMods Login (Personal API Key)

Unlike KYBER (which used its own registered SSO key), **Kyber Outpost** authenticates using your own **Personal API Key**:

1. Click **Login** in the NexusMods prompt or **Settings -> Accounts -> NexusMods**.
2. Read the API key notice and press **OK** to show the login browser.
3. Sign in with your NexusMods account. You will be redirected automatically to `https://www.nexusmods.com/settings/api-keys`.
4. If you have not generated a Personal API Key yet, scroll down and click **Request API Key**. Kyber Outpost automatically detects the key from the page, validates it directly against `api.nexusmods.com`, and finishes login.
5. Your Personal API Key is encrypted locally using **Windows DPAPI** (`CryptProtectData`, scoped to your Windows user account) before being saved in local settings.

## Troubleshooting

| Problem | What to check |
|---|---|
| Game not found | Place the Launcher beside `starwarsbattlefrontii.exe`, or check the game's Windows installation record. |
| Unwrapper fails | Check its output, support files, and that the input is the original executable. |
| Configuration cannot be saved | Give your Windows user Modify permission for the game folder and `anadius.cfg`. Program Files gave me problems with this. |
| Crash on startup / mismatched game version | Make sure the game is updated to the latest no-Denuvo build. Older Denuvo executables have different memory offsets and are not compatible with this `Kyber.dll`. |
| Room missing or connection fails | Check both firewalls, the host's IP address, and Wi-Fi client isolation. Try DIRECT IP. |
| Missing VanillaBundleAggregation.kb | Supply the compatible file next to `Kyber.dll` or launch without mods. This also applies to players joining with `kyber_cli`, which needs the file whenever the host has mods. |

The default LAN ports are **UDP 25200** for the game, **UDP 25201** for discovery, and **TCP 25202** for room information and mods. A [firewall helper](tool/allow_lan_firewall.ps1) is available for configuring rules manually.

## Building

See [BUILDING.md](BUILDING.md) for build instructions. Local Windows builds are placed in `Launcher/build/windows/x64/runner/Release`.

## License

[GPL-3.0](LICENSE)
