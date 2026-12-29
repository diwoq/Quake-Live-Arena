# How QLA differs from Quake Zero

**English** / [Русский](QLA-vs-Quake-Zero.ru.md)

Even if you only play on Quake Live servers, QLA offers a separate launcher, its own config file, a local chat filter and additional HUD and zoom settings.

This comparison with [Quake Zero 4.1.0-beta-1](https://github.com/foressssst/ioquakezero/commit/0734ef4) covers the engine and the Quake Live client. See the [documentation](Documentation.md) for features specific to Quake III Arena.

## Installation and settings

- **[QLA Launcher](https://github.com/diwoq/QLA-Launcher/releases/latest)** ships separately for Windows and Linux. Use it to install and update QLA, import Quake III Arena packs and launch the game. You can also [download the game archives](https://github.com/diwoq/Quake-Live-Arena/releases) for manual installation.
- **Portable profile.** QLA writes settings to `baseqz/qlaconfig.cfg` and `baseqz/qlarepconfig.cfg`. On first launch without a QLA profile, QLA looks for `qzconfig.cfg` in `baseqz/` first, then in `baseq3/`. It copies `repconfig.cfg` from the same folder if present. When a legacy `qlaconfig.cfg` has no neighboring `qzconfig.cfg`, QLA copies bindings from `repconfig.cfg` and preserves the original.

## Engine and input

- **Minimize and restore on Windows.** Set `in_minimize "CTRL+SHIFT+M"` to assign a global shortcut. Press it once to minimize the game and again to restore it. You can also use a single key, such as `in_minimize F11`. The shortcut is off by default. Use `in_minimize ""` to clear it.
- **Frame timing.** The client polls the mouse and keyboard after waiting for the FPS cap. Steam and Discord background tasks run after the client renders each frame.

## Chat and voice in Quake Live

Quake Zero sends `mute` to the server. In QLA, it controls your local chat filter. To find a player's ID, enter `mute` or enable scoreboard IDs with `cg_drawScoreboardID 1`.

| Command | What it does |
| --- | --- |
| `mute 3` / `unmute 3` | Hide or restore player 3's chat messages and notification sounds. Voice stays on. |
| `voipmute` | List players, their IDs and their voice mute status. |
| `voipmute 3` / `voipunmute 3` | Mute or unmute player 3's voice. In Quake Live, muting a player's voice also hides their chat messages. |
| `cmd mute 3` / `cmd unmute 3` | Send the command to the server. Server moderation requires the appropriate permissions. |

Quake Zero's `clientmute 3` command still toggles voice mute. QLA remembers your choices across maps and restarts. It stores chat filters in `chatfilter.txt` and voice filters in `voipfilter.txt`. In Quake Live, filters follow players by Steam ID even when their player numbers change.

## HUD, zoom and weapons

- **Player IDs.** Set `cg_drawScoreboardID 1` to show IDs on scoreboard portraits, including in duels. IDs are hidden by default.
- **Off-screen teammates.** Markers along the edges of the HUD point toward teammates outside your view. Use `cg_drawHudMarkers 1` to enable them independently of **Teammate POIs**, names and sprites, or `cg_drawHudMarkers 0` to hide them. Set the size range with `cg_hudMarkerMinSize` and `cg_hudMarkerMaxSize` (defaults 8 and 24).
- **OSP2-BE zoom.** QLA adds `cg_zoomScaling 2` to the existing Quake Zero modes. It scales mouse sensitivity automatically with the current field of view and ignores `cg_zoomSensitivity`. In this mode, `cg_fov` and `cg_zoomFov` accept values from 1 to 160. Set `cg_fovAspect 0` for horizontal FOV or `1` to scale from a 4:3 reference. Quake Live zoom remains the default (`cg_zoomScaling 1`).
- **Lightning Gun.** If you hold fire while switching to the Lightning Gun, the beam and firing sound start only when the weapon is ready to fire.
