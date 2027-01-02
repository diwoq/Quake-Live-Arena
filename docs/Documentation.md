# QLA · Documentation

[Overview](../README.md)　·　[Download](https://github.com/diwoq/Quake-Live-Arena/releases)　·　**Documentation**　·　[Development](Development.md)

**English** / [Русский](Documentation.ru.md)

---

## Requirements

QLA requires legally acquired copies of Quake Live and Quake III Arena. Original game assets are not included.

## Installation

1. Extract the [QLA ZIP](https://github.com/diwoq/Quake-Live-Arena/releases) into your **Quake Live** folder.
2. Copy `pak0.pk3` through `pak8.pk3` from `Quake III Arena/baseq3/` to `Quake Live/q3a/`.
3. Run `qla.exe` and play!

## Connecting from the console

Replace `<address>` with the server address and port. Use a protocol flag if you know the server protocol.

| Command | Game |
| --- | --- |
| `connect -91 <address>` | Quake Live |
| `connect -68 <address>` | Quake III Arena |
| `connect -71 <address>` | Quake III Arena |

## Configuration

QLA and Quake Zero can share an installation directory in either installation order. Shared data lives in `baseqz/`. QLA keeps its modules and assets in `baseqz/qla/`. Outside Steam, QLA moves legacy `baseq3/` files into `baseqz/` and adds a `.baseq3` suffix to conflicting legacy files. Installations with `quakelive_steam.exe` retain the original `baseq3/`.

By default, QLA stores settings and bindings in `baseqz/qlaconfig.cfg` and `baseqz/qlarepconfig.cfg` under the game directory. Quake Zero keeps its own `qzconfig.cfg` and `repconfig.cfg`. On first launch without an existing QLA profile, QLA copies settings and bindings from these Quake Zero files. Each client saves subsequent changes independently. To use another profile, add `+set fs_homepath "path"`.

QLA loads the Quake III Arena archives only for protocols 68 and 71. Downloaded maps keep their server PK3 names in your profile’s `q3a/` folder. Other downloaded packages are stored in the same folder as `<checksum>.pk3`.

### Bright items and weapons

[Custom palette and default colors by category](Guides.md)

In **Settings → Video**, select Bright Items or set `cg_drawBrightItems` to `0` (off), `1` (solid) or `2` (animated). This affects 3D pickups and flags, including carried flags. Weapons keep the `cg_drawBrightWeapons` bitmask (use `8` for weapons on the map). Set `cg_brightWeaponsShader` to `1` or `2` independently.

Enable `cg_drawBrightGrenades 1` to apply the Bright Weapons mask, shader and outline to grenades. Grenades retain their RGB and take opacity from `weapon_grenadelauncher`. With no owner information, enable all player bits (1 + 2 + 4). Spectators use bit 16.

The shared [default palette](../content/pak01/brightitems/default.cfg) ships in `pak01.pk3`. Create `baseqz/brightitems/my.cfg`, set `cg_brightItemsConfig my` and run `vid_restart` to load it. You can copy an entire OSP2-BE `beinfo.cfg` or append individual lines.

```cfg
item_health_mega             0x0080FFFF
team_CTF_neutralflag         0xFFFFFFFF
brightcolor_weapon_railgun   #00FFFF80;
brightcolor_item_armor_body  1 0 0 0.75;
```

The last valid entry for each item wins. Unlisted items keep their built-in colors. The last hex byte or fourth component (0 to 1) sets opacity. Colors without alpha are opaque. QLA ignores the global OSP2-BE opacity settings. `cg_brightWeaponsBrightness` scales weapon RGB from 0 to 1 (default 1) without changing opacity.

Set `cg_brightItemsOutline` and `cg_brightWeaponsOutline` from `0` (off) to `3` (thick). Append `Color` to either name to set its `0xRRGGBBAA` color or `Edge` to toggle a dark rim (`0` or `1`).

## Demo screenshots

Open a demo with `demo <name>`, pause on a frame and run `previewMark arena standard`. This appends the demo name and current position in milliseconds to `baseqz/previews/standard.cfg`. A set holds up to five uniquely named shots across multiple demos. Use ASCII letters, digits, hyphens and underscores for shot and set names. The default set is `standard`.

Example set for a demo named `match`

```text
previewDemo "match"
previewShot 2053 "arena"
previewShot 4571 "combat"
```

Load the desired profile, apply graphics settings and run `configPreview standard` from the menu. QLA advances demo time in steps of up to 10 ms, hides playback controls and uses the profile's FOV and crosshair. It saves PNGs to `baseqz/screenshots/config-preview/`, replacing files with matching names, then returns to the menu.

For batch capture use `+set fs_homepath "profile_path" +configPreview standard quit`. The optional `quit` closes the client after processing. Check the log for `configPreview: complete` and the expected shot count. Keep the build, renderer and resolution identical when comparing profiles.

## Downloading Quake III Arena maps

Enter `download cpm1a` or `dlmap cpm1a` in the console. QLA downloads the map from [ws.q3df.org](https://ws.q3df.org/), verifies the archive and saves it as `q3a/map_cpm1a.pk3` in your profile. Enter `download -` to cancel.

## Local mute and Team Tasks

Use `mute 3` to hide player 3’s public, team and private messages and silence their chat beeps. Use `unmute 3` to restore them. Run `mute` without a number to see player IDs and mute status. The client stores mutes in `chatfilter.txt` by Steam ID or, when unavailable, by name including color codes. Server admins can use `cmd mute 3` and `cmd unmute 3` for server-wide moderation.

In Quake III Arena, `mutetasks 3` and `unmutetasks 3` separately disable and enable player 3’s markers. Run `mutetasks` to list players and marker mute status. The client saves these preferences by name in `teamtaskfilter.txt`.

In team modes, `teamTaskClients` lists your team. Spectators see both teams. Green `Yes` means the client received a valid marker from that player. Red `No` means none has been received yet.

## Voice chat

Use `bind v +voice` for push-to-talk. The same key works with Steam Voice on QL and with Opus on protocol 71 servers that support it.

On protocol 71, the default target is everyone. Use `voipSendTo team` to follow your current team and `voipSendTo all` to switch back. The server may restrict who can hear you.

| Setting | Effect |
|---|---|
| `cl_voip 0` | Disables incoming and outgoing Opus voice. Set to `1` to enable it. |
| `cl_voipReleaseDelay 0.5` | Keeps sending after key release or silence for 0 to 5 seconds. |
| `cl_voipUseVAD 1` | Keeps the microphone open during play and sends speech automatically. Push-to-talk keys have no effect in this mode. Off by default. |
| `cl_voipVADThreshold 0.25` | Sets the activation threshold as a percentage of full-scale power before gain. Raise it if background noise triggers transmission. |
| `cl_voipVADPreRoll 0.3` | Includes up to one second of audio before activation. Set to `0` to disable pre-roll. |
| `cl_voipGameVolume 0.2` | Lowers game and music volume to 20% while others speak, including Steam Voice. The default of `1` keeps the volume unchanged. |

Use `voip gain 3 0.5` to halve player 3’s volume. Gain ranges from 0 to 10. Use `voipmute 3` to mute player 3, `voipunmute 3` to unmute them, or `clientmute 3` to toggle mute. Other commands include `voip ignore 3`, `voip unignore 3`, `voip muteall` and `voip unmuteall`. Run `voipmute` without an ID to list players and their mute status. Voice mutes persist across maps and restarts in `voipfilter.txt` by name in Quake III Arena and by Steam ID with the player name in Quake Live. Individual gain resets when the name changes, the slot becomes empty or you reconnect.
