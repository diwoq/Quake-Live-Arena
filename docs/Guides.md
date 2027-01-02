# Bright Weapons & Bright Items

**English** / [Русский](Guides.ru.md) · [Instant Replay](#instant-replay)

**[Download the full palette (59 entries)](https://github.com/diwoq/Quake-Live-Arena/raw/refs/heads/main/content/pak01/brightitems/default.cfg)** · [Browse by category](#default-colors)

Save the file as `baseqz/brightitems/custom.cfg` and edit the colors you want. Create the `brightitems` folder if needed.

## Custom palette

You can also start with an empty file. List only the colors you want to change. This example makes the railgun and its ammo purple and the Mega Health pickup cyan at 50% opacity.

```cfg
weapon_railgun     0xAA44FFFF
ammo_slugs         0xAA44FFFF
item_health_mega   0x00FFFF80
```

Run these commands in the console to highlight 3D pickups and weapons on the map and load the palette.

```cfg
cg_simpleItems 0
cg_drawBrightItems 1
cg_drawBrightWeapons 8
cg_brightWeaponsShader 1
cg_brightItemsConfig custom
vid_restart
```

For animated highlights, set `cg_drawBrightItems 2` or `cg_brightWeaponsShader 2`. To include held weapons, add the values you want to `8` — `1` for your own, `2` for teammates, `4` for enemies and `16` while spectating.

Run `vid_restart` after edits. To reset, set `cg_brightItemsConfig default` and run `vid_restart` again.

## Color and opacity

The last two digits in `0xRRGGBBAA` control opacity — `FF` for 100%, `80` for 50% and `00` for 0%. Omitting `AA` gives full opacity. Weapons and ammo have separate entries. The last valid line for each name wins.

**OSP2-BE.** Copy the entire `beinfo.cfg` to `baseqz/brightitems/custom.cfg` or append individual lines to your palette. Both formats work.

```cfg
brightcolor_weapon_railgun #AA44FFFF;
brightcolor_item_health_mega 0 1 1 0.5;
```

## Default colors

[All 59 entries in default.cfg](../content/pak01/brightitems/default.cfg)

<details>
<summary>Weapons (14)</summary>

```cfg
weapon_gauntlet              0x00D7FFFF
weapon_machinegun            0xFFFF00FF
weapon_shotgun               0xFF7D00FF
weapon_grenadelauncher       0x018F11FF
weapon_rocketlauncher        0xFF0000FF
weapon_lightning             0xFFFFB0FF
weapon_railgun               0x02E801FF
weapon_plasmagun             0xC400FFFF
weapon_bfg                   0x005AFFFF
weapon_grapplinghook         0x51AADCFF
weapon_nailgun               0x03FCB2FF
weapon_prox_launcher         0xFF007CFF
weapon_chaingun              0xB6B6B6FF
weapon_hmg                   0xCEA500FF
```

</details>

<details>
<summary>Ammo (13)</summary>

```cfg
ammo_shells                  0xFF7D00FF
ammo_bullets                 0xFFFF00FF
ammo_grenades                0x018F11FF
ammo_cells                   0xC400FFFF
ammo_lightning               0xFFFFB0FF
ammo_rockets                 0xFF0000FF
ammo_slugs                   0x02E801FF
ammo_bfg                     0x005AFFFF
ammo_nails                   0x03FCB2FF
ammo_mines                   0xFF007CFF
ammo_belt                    0xB6B6B6FF
ammo_hmg                     0xCEA500FF
ammo_pack                    0xFFFFFFFF
```

</details>

<details>
<summary>Armor (5)</summary>

```cfg
item_armor_shard             0x7DB047FF
item_armor_combat            0xFFFF00FF
item_armor_body              0xFF0000FF
item_armor_jacket            0x00FF00FF
item_spawnarmor              0xFFFFFFFF
```

</details>

<details>
<summary>Health (4)</summary>

```cfg
item_health_small            0x00FF00FF
item_health                  0xFFFF00FF
item_health_large            0xFF8000FF
item_health_mega             0x2699F2FF
```

</details>

<details>
<summary>Powerups (6)</summary>

```cfg
item_quad                    0x00E3F1FF
item_enviro                  0xFFA601FF
item_haste                   0xFFFF00FF
item_invis                   0x9999FFFF
item_regen                   0xFF0000FF
item_flight                  0xFFFF33FF
```

</details>

<details>
<summary>Runes (4)</summary>

```cfg
item_scout                   0xFFFF00FF
item_guard                   0xFF0000FF
item_doubler                 0x00E3F1FF
item_armorregen              0x00FF00FF
```

</details>

<details>
<summary>Holdables (5)</summary>

```cfg
holdable_teleporter          0x00FFFFFF
holdable_medkit              0xFF0000FF
holdable_kamikaze            0xFF8000FF
holdable_portal              0x00E3F1FF
holdable_invulnerability     0xFFFF00FF
```

</details>

<details>
<summary>Team (5)</summary>

```cfg
team_CTF_redflag             0xFF0000FF
team_CTF_blueflag            0x0022FFFF
team_CTF_neutralflag         0xFFFFFFFF
item_redcube                 0xFF0000FF
item_bluecube                0x0022FFFF
```

</details>

<details>
<summary>Keys (3)</summary>

```cfg
item_key_silver              0xC0C0C0FF
item_key_gold                0xFFD700FF
item_key_master              0xFFFFFFFF
```

</details>

---

# Instant Replay

Just landed a midair rocket? Press a key after the frag to save the last few seconds of play, just like in NVIDIA ShadowPlay. Choose the format as you play.

| Video Replay · MP4 | Demo Replay · In-game demo |
| --- | --- |
| Save a clip to `videos/replays/` to share with friends. Add the **Instant Replay** overlay to OBS to play the clip automatically on stream. | Save the moment to `demos/` to watch in game or use in a frag movie. Skip recording the whole match and searching for the right moment. |
| **Save Replay Video** · `replay` | **Save Replay Demo** · `replaydemo` |

On Quake III Arena servers, only demo replays are available.

## How to enable Instant Replay

Before the match, open **Settings → Streaming**. Enable **Streamer Mode** for both formats or **Replay Buffer** for demos alone. Set **Replay Length** to 5–60 seconds and assign a key to each format you want.

To use a CFG instead, try this example. **F8** saves the last 30 seconds as a video and **F9** saves them as a demo. Replace these keys if you already use them for something else.

```cfg
seta cl_streamerMode 1
seta cl_replaySeconds 30
bind F8 "replay"
bind F9 "replaydemo"
```

**Demos only with Streamer Mode off.** Enable the buffer and bind a single key. Here the buffer holds 30 seconds, but **F9** saves just the last 10.

```cfg
seta cl_replayBuffer 1
seta cl_replaySeconds 30
bind F9 "replaydemo 10"
```
