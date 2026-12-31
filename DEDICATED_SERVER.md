# Dedicated Server Guide (CLI)

This guide shows how to start a **Kyber Outpost** dedicated server without opening the Launcher or rendering the game client, along with every available mode and map ID.

## Quick Start

Open a terminal inside your game / Kyber Outpost folder and run:

```powershell
cli\kyber_cli.exe start_server --server-name "My LAN Server" --mode Mode1 --map S6_2/Geonosis_02/Levels/Geonosis_02/Geonosis_02 --max-players 40
```

If you omit `--mode` and `--map`, the server defaults to **Heroes Versus Villains** (`HeroesVersusVillains`) on **Geonosis** (`S5_1/Levels/MP/Geonosis_01/Geonosis_01`).

## How Players Join

The dedicated server automatically runs **LAN UDP discovery (`UDP 25201`)** and the **LAN HTTP mod server (`TCP 25202`)**, just like hosting from the Launcher.

1. Make sure **UDP 25200**, **UDP 25201**, and **TCP 25202** are allowed through Windows Firewall on the host machine (you can run [`tool/allow_lan_firewall.ps1`](tool/allow_lan_firewall.ps1)).
2. On another computer on the same LAN, open the Launcher, go to **HOME**, refresh the server list, and select your server. Required mods are downloaded directly from the host over TCP `25202`.
3. If the server does not appear (for example over a VPN/Virtual LAN), use **DIRECT IP** with `<host-ip>:25200` (for example `192.168.1.50:25200`), or via CLI:
   ```powershell
   cli\kyber_cli.exe start_game --connect-ip 192.168.1.50:25200
   ```

## Command Options

| Option | Description |
|---|---|
| `--server-name`, `-n` | Server name (default: `Kyber Outpost LAN Server`). |
| `--server-password`, `-p` | Optional server password. |
| `--server-description` | Optional server description. |
| `--max-players` | Maximum players allowed (default: `40`). |
| `--server-port` | UDP game server port (default: `25200`). |
| `--http-port` | TCP LAN HTTP mod server port (default: `25202`, or `server-port + 2`). |
| `--mode` | Game mode ID (see list below). |
| `--map` | Map ID compatible with the chosen mode (see list below). |
| `--rotation-file <path>` | Text file with a map rotation (`mode;map` per line). |
| `--startup-commands <path>` | Text file with console commands run when a level loads. |
| `--hide-console` | Hides the Kyber server console window. |
| `--mod-folder <path>` | Folder containing a single `.kbcollection` file and its `.fbmod` files. |
| `--collection-file <path>` | Path to a `.kbcollection` mod collection file. |
| `--collection-mods-directory <path>` | Folder containing the `.fbmod` files for `--collection-file`. |
| `--raw-mods <path>` | Path to a JSON file listing mods to load. |
| `--game-path <path>` | Custom path to the game folder if not next to the Launcher. |
| `--name <nickname>` | Local profile nickname used by the server process (default: `Jedha`). |
| `--module-path <path>` | Custom directory containing `Kyber.dll`. |
| `--interface-port <port>` | Custom local gRPC interface port. |

## Map Rotation File

To cycle through multiple maps/modes automatically, create a text file (for example `rotation.txt`) with one `mode;map` entry per line (`#` lines are ignored):

```text
# Supremacy rotation
Mode1;S6_2/Geonosis_02/Levels/Geonosis_02/Geonosis_02
Mode1;S7_1/Levels/Kamino_03/Kamino_03
Mode1;S7_2/Levels/Naboo_03/Naboo_03

# Galactic Assault on Hoth
PlanetaryBattles;Levels/MP/Hoth_01/Hoth_01
```

Then pass it with `--rotation-file`:

```powershell
cli\kyber_cli.exe start_server --server-name "My Rotation Server" --rotation-file rotation.txt --max-players 40
```

## All Modes Summary

| Mode Name | `--mode` ID | Default Max Players |
|---|---|---:|
| Heroes Versus Villains | `HeroesVersusVillains` | 8 |
| Galactic Assault | `PlanetaryBattles` | 40 |
| Supremacy | `Mode1` | 40 |
| CO-OP Attack | `Mode9` | 4 |
| CO-OP Defend | `ModeDefend` | 4 |
| Strike | `PlanetaryMissions` | 16 |
| Extraction | `Mode5` | 16 |
| Blast | `Blast` | 16 |
| Ewok Hunt | `Mode3` | 20 |
| Jetpack Cargo | `ModeC` | 20 |
| Starfighter Assault | `SpaceBattle` | 24 |
| Hero Starfighters | `Mode7` | 8 |
| Hero Showdown | `Mode6` | 4 |

## Modes and Compatible Maps

Copy the exact **Mode ID** into `--mode` and a compatible **Map ID** into `--map`.

### Heroes Versus Villains (`HeroesVersusVillains`) — Max 8

| Map Name | `--map` ID |
|---|---|
| Geonosis | `S5_1/Levels/MP/Geonosis_01/Geonosis_01` |
| Kamino | `Levels/MP/Kamino_01/Kamino_01` |
| Naboo | `Levels/MP/Naboo_02/Naboo_02` |
| Kashyyyk | `Levels/MP/Kashyyyk_01/Kashyyyk_01` |
| Felucia | `S8/Felucia/Levels/MP/Felucia_01/Felucia_01` |
| Republic Venator | `S7_2/Levels/Naboo_03/Naboo_03` |
| Separatist Dreadnought | `S6_2/Geonosis_02/Levels/Geonosis_02/Geonosis_02` |
| Kessel | `S3/Levels/Kessel_01/Kessel_01` |
| Scarif | `S9_3/Scarif/Levels/MP/Scarif_02/Scarif_02` |
| Tatooine - Mos Eisley | `Levels/MP/Tatooine_01/Tatooine_01` |
| Yavin | `Levels/MP/Yavin_01/Yavin_01` |
| Hoth | `Levels/MP/Hoth_01/Hoth_01` |
| Bespin | `S2/Levels/CloudCity_01/CloudCity_01` |
| Tatooine - Jabba's Palace | `S2_2/Levels/JabbasPalace_01/JabbasPalace_01` |
| Endor | `Levels/MP/Endor_01/Endor_01` |
| Death Star II | `Levels/MP/DeathStar02_01/DeathStar02_01` |
| Jakku | `Levels/MP/Jakku_01/Jakku_01` |
| Takodana | `Levels/MP/Takodana_01/Takodana_01` |
| Starkiller Base | `Levels/MP/StarKiller_01/StarKiller_01` |
| Crait | `S9_3/Crait/Crait_02` |
| Ajan Kloss | `S9/Paintball/Levels/MP/Paintball_01/Paintball_01` |
| MC85 Star Cruiser | `S9/Takodana_02/Takodana_02` |
| Resurgent Star Destroyer | `S9/Jakku_02/Jakku_02` |

### Galactic Assault (`PlanetaryBattles`) — Max 40

| Map Name | `--map` ID |
|---|---|
| Geonosis | `S5_1/Levels/MP/Geonosis_01/Geonosis_01` |
| Kamino | `Levels/MP/Kamino_01/Kamino_01` |
| Naboo | `Levels/MP/Naboo_01/Naboo_01` |
| Kashyyyk | `Levels/MP/Kashyyyk_01/Kashyyyk_01` |
| Tatooine | `Levels/MP/Tatooine_01/Tatooine_01` |
| Yavin | `Levels/MP/Yavin_01/Yavin_01` |
| Hoth | `Levels/MP/Hoth_01/Hoth_01` |
| Endor | `Levels/MP/Endor_01/Endor_01` |
| Death Star II | `Levels/MP/DeathStar02_01/DeathStar02_01` |
| Jakku | `Levels/MP/Jakku_01/Jakku_01` |
| Takodana | `Levels/MP/Takodana_01/Takodana_01` |
| Starkiller Base | `Levels/MP/StarKiller_01/StarKiller_01` |
| Crait | `S1/Levels/Crait_01/Crait_01` |

### Supremacy (`Mode1`) — Max 40

| Map Name | `--map` ID |
|---|---|
| Geonosis | `S6_2/Geonosis_02/Levels/Geonosis_02/Geonosis_02` |
| Kamino | `S7_1/Levels/Kamino_03/Kamino_03` |
| Naboo | `S7_2/Levels/Naboo_03/Naboo_03` |
| Kashyyyk | `S7/Levels/Kashyyyk_02/Kashyyyk_02` |
| Felucia | `S8/Felucia/Levels/MP/Felucia_01/Felucia_01` |
| Scarif | `S9_3/Scarif/Levels/MP/Scarif_02/Scarif_02` |
| Tatooine | `S9_3/Tatooine_02/Tatooine_02` |
| Yavin | `Levels/MP/Yavin_01/Yavin_01` |
| Hoth | `S9_3/Hoth_02/Hoth_02` |
| Death Star II | `Levels/MP/DeathStar02_01/DeathStar02_01` |
| Jakku | `S9/Jakku_02/Jakku_02` |
| Takodana | `S9/Takodana_02/Takodana_02` |
| Ajan Kloss | `S9/Paintball/Levels/MP/Paintball_01/Paintball_01` |

### CO-OP Attack (`Mode9`) — Max 4

| Map Name | `--map` ID |
|---|---|
| Geonosis | `S5_1/Levels/MP/Geonosis_01/Geonosis_01` |
| Kamino | `Levels/MP/Kamino_01/Kamino_01` |
| Naboo | `S7_2/Levels/Naboo_03/Naboo_03` |
| Kashyyyk | `S7/Levels/Kashyyyk_02/Kashyyyk_02` |
| Felucia | `S8/Felucia/Levels/MP/Felucia_01/Felucia_01` |
| Republic Venator | `S7_1/Levels/Kamino_03/Kamino_03` |
| Separatist Dreadnought | `S6_2/Geonosis_02/Levels/Geonosis_02/Geonosis_02` |
| Kessel | `S3/Levels/Kessel_01/Kessel_01` |
| Scarif | `S9_3/Scarif/Levels/MP/Scarif_02/Scarif_02` |
| Tatooine - Mos Eisley | `Levels/MP/Tatooine_01/Tatooine_01` |
| Yavin | `Levels/MP/Yavin_01/Yavin_01` |
| Hoth | `Levels/MP/Hoth_01/Hoth_01` |
| Tatooine - Jabba's Palace | `S2_2/Levels/JabbasPalace_01/JabbasPalace_01` |
| Endor | `Levels/MP/Endor_01/Endor_01` |
| Death Star II | `Levels/MP/DeathStar02_01/DeathStar02_01` |
| Jakku | `S9/Jakku_02/Jakku_02` |
| Takodana | `S9/Takodana_02/Takodana_02` |
| Starkiller Base | `S9/StarKiller_02/StarKiller_02` |
| Ajan Kloss | `S9/Paintball/Levels/MP/Paintball_01/Paintball_01` |
| MC85 Star Cruiser | `S9_3/COOP_NT_MC85/COOP_NT_MC85` |
| First Order Star Destroyer | `S9_3/COOP_NT_FOSD/COOP_NT_FOSD` |

### CO-OP Defend (`ModeDefend`) — Max 4

| Map Name | `--map` ID |
|---|---|
| Geonosis | `S5_1/Levels/MP/Geonosis_01/Geonosis_01` |
| Kamino | `Levels/MP/Kamino_01/Kamino_01` |
| Naboo | `S7_2/Levels/Naboo_03/Naboo_03` |
| Kashyyyk | `S7/Levels/Kashyyyk_02/Kashyyyk_02` |
| Felucia | `S8/Felucia/Levels/MP/Felucia_01/Felucia_01` |
| Republic Venator | `S7_1/Levels/Kamino_03/Kamino_03` |
| Separatist Dreadnought | `S6_2/Geonosis_02/Levels/Geonosis_02/Geonosis_02` |
| Kessel | `S3/Levels/Kessel_01/Kessel_01` |
| Scarif | `S9_3/Scarif/Levels/MP/Scarif_02/Scarif_02` |
| Tatooine - Mos Eisley | `Levels/MP/Tatooine_01/Tatooine_01` |
| Yavin | `Levels/MP/Yavin_01/Yavin_01` |
| Hoth | `Levels/MP/Hoth_01/Hoth_01` |
| Tatooine - Jabba's Palace | `S2_2/Levels/JabbasPalace_01/JabbasPalace_01` |
| Endor | `Levels/MP/Endor_01/Endor_01` |
| Death Star II | `Levels/MP/DeathStar02_01/DeathStar02_01` |
| Jakku | `S9/Jakku_02/Jakku_02` |
| Takodana | `S9/Takodana_02/Takodana_02` |
| Starkiller Base | `S9/StarKiller_02/StarKiller_02` |
| Ajan Kloss | `S9/Paintball/Levels/MP/Paintball_01/Paintball_01` |
| MC85 Star Cruiser | `S9_3/COOP_NT_MC85/COOP_NT_MC85` |
| First Order Star Destroyer | `S9_3/COOP_NT_FOSD/COOP_NT_FOSD` |

### Strike (`PlanetaryMissions`) — Max 16

| Map Name | `--map` ID |
|---|---|
| Kamino | `Levels/MP/Kamino_01/Kamino_01` |
| Naboo | `Levels/MP/Naboo_01/Naboo_01` |
| Kashyyyk | `Levels/MP/Kashyyyk_01/Kashyyyk_01` |
| Tatooine | `Levels/MP/Tatooine_01/Tatooine_01` |
| Yavin | `Levels/MP/Yavin_01/Yavin_01` |
| Hoth | `Levels/MP/Hoth_01/Hoth_01` |
| Endor | `Levels/MP/Endor_01/Endor_01` |
| Death Star II | `Levels/MP/DeathStar02_01/DeathStar02_01` |
| Jakku | `Levels/MP/Jakku_01/Jakku_01` |
| Takodana | `Levels/MP/Takodana_01/Takodana_01` |
| Starkiller Base | `Levels/MP/StarKiller_01/StarKiller_01` |
| Crait | `S1/Levels/Crait_01/Crait_01` |

### Extraction (`Mode5`) — Max 16

| Map Name | `--map` ID |
|---|---|
| Kessel | `S3/Levels/Kessel_01/Kessel_01` |
| Tatooine | `S2_2/Levels/JabbasPalace_01/JabbasPalace_01` |

### Blast (`Blast`) — Max 16

| Map Name | `--map` ID |
|---|---|
| Geonosis | `S5_1/Levels/MP/Geonosis_01/Geonosis_01` |
| Kamino | `Levels/MP/Kamino_01/Kamino_01` |
| Naboo - Theed Palace | `Levels/MP/Naboo_01/Naboo_01` |
| Naboo - Palace Hangar | `Levels/MP/Naboo_02/Naboo_02` |
| Kashyyyk | `Levels/MP/Kashyyyk_01/Kashyyyk_01` |
| Kessel | `S3/Levels/Kessel_01/Kessel_01` |
| Tatooine - Mos Eisley | `Levels/MP/Tatooine_01/Tatooine_01` |
| Yavin | `Levels/MP/Yavin_01/Yavin_01` |
| Hoth | `Levels/MP/Hoth_01/Hoth_01` |
| Bespin | `S2/Levels/CloudCity_01/CloudCity_01` |
| Tatooine - Jabba's Palace | `S2_2/Levels/JabbasPalace_01/JabbasPalace_01` |
| Endor - Research Station 9 | `Levels/MP/Endor_01/Endor_01` |
| Endor - Ewok Village | `S2_1/Levels/Endor_02/Endor_02` |
| Death Star II | `Levels/MP/DeathStar02_01/DeathStar02_01` |
| Jakku | `Levels/MP/Jakku_01/Jakku_01` |
| Takodana | `Levels/MP/Takodana_01/Takodana_01` |
| Starkiller Base | `Levels/MP/StarKiller_01/StarKiller_01` |
| Crait | `S1/Levels/Crait_01/Crait_01` |

### Ewok Hunt (`Mode3`) — Max 20

| Map Name | `--map` ID |
|---|---|
| Endor - Ewok Village | `S2_1/Levels/Endor_02/Endor_02` |
| Endor - Research Station 9 | `S8_1/Endor_04/Endor_04` |

### Jetpack Cargo (`ModeC`) — Max 20

| Map Name | `--map` ID |
|---|---|
| Tatooine | `Levels/MP/Tatooine_01/Tatooine_01` |
| Yavin | `Levels/MP/Yavin_01/Yavin_01` |
| Bespin | `S2/Levels/CloudCity_01/CloudCity_01` |

### Starfighter Assault (`SpaceBattle`) — Max 24

| Map Name | `--map` ID |
|---|---|
| Ryloth | `Levels/Space/SB_DroidBattleShip_01/SB_DroidBattleShip_01` |
| Kamino | `Levels/Space/SB_Kamino_01/SB_Kamino_01` |
| Fondor | `Levels/Space/SB_Fondor_01/SB_Fondor_01` |
| Endor | `Levels/Space/SB_Endor_01/SB_Endor_01` |
| Unknown Regions | `Levels/Space/SB_Resurgent_01/SB_Resurgent_01` |
| D'Qar | `S1/Levels/Space/SB_SpaceBear_01/SB_SpaceBear_01` |

### Hero Starfighters (`Mode7`) — Max 8

| Map Name | `--map` ID |
|---|---|
| Ryloth | `Levels/Space/SB_DroidBattleShip_01/SB_DroidBattleShip_01` |
| Kamino | `Levels/Space/SB_Kamino_01/SB_Kamino_01` |
| Fondor | `Levels/Space/SB_Fondor_01/SB_Fondor_01` |
| Endor | `Levels/Space/SB_Endor_01/SB_Endor_01` |
| Unknown Regions | `Levels/Space/SB_Resurgent_01/SB_Resurgent_01` |
| D'Qar | `S1/Levels/Space/SB_SpaceBear_01/SB_SpaceBear_01` |

### Hero Showdown (`Mode6`) — Max 4

| Map Name | `--map` ID |
|---|---|
| Geonosis | `S5_1/Levels/MP/Geonosis_01/Geonosis_01` |
| Kamino | `Levels/MP/Kamino_01/Kamino_01` |
| Naboo | `Levels/MP/Naboo_02/Naboo_02` |
| Kashyyyk | `Levels/MP/Kashyyyk_01/Kashyyyk_01` |
| Felucia | `S8/Felucia/Levels/MP/Felucia_01/Felucia_01` |
| Republic Venator | `S7_2/Levels/Naboo_03/Naboo_03` |
| Separatist Dreadnought | `S6_2/Geonosis_02/Levels/Geonosis_02/Geonosis_02` |
| Kessel | `S3/Levels/Kessel_01/Kessel_01` |
| Scarif | `S9_3/Scarif/Levels/MP/Scarif_02/Scarif_02` |
| Tatooine - Mos Eisley | `Levels/MP/Tatooine_01/Tatooine_01` |
| Yavin | `Levels/MP/Yavin_01/Yavin_01` |
| Hoth | `Levels/MP/Hoth_01/Hoth_01` |
| Bespin | `S2/Levels/CloudCity_01/CloudCity_01` |
| Tatooine - Jabba's Palace | `S2_2/Levels/JabbasPalace_01/JabbasPalace_01` |
| Endor | `Levels/MP/Endor_01/Endor_01` |
| Death Star II | `Levels/MP/DeathStar02_01/DeathStar02_01` |
| Jakku | `Levels/MP/Jakku_01/Jakku_01` |
| Takodana | `Levels/MP/Takodana_01/Takodana_01` |
| Starkiller Base | `Levels/MP/StarKiller_01/StarKiller_01` |
| Crait | `S9_3/Crait/Crait_02` |
| Ajan Kloss | `S9/Paintball/Levels/MP/Paintball_01/Paintball_01` |
| MC85 Star Cruiser | `S9/Takodana_02/Takodana_02` |
| Resurgent Star Destroyer | `S9/Jakku_02/Jakku_02` |
