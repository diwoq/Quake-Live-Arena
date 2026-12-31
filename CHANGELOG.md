# QLA changelog

Dates follow the tagged commits. For alpha-1 through alpha-3, which have no local tags, dates follow the commits that set the version.

## 0.0.3 (2026-12-31)

- The console now shows player chat in a separate pane by default. Use `con_chat 0` to hide the pane, `con_chatWidth` to resize it and `con_chatAntiSpam` to control which channels merge repeated messages within five seconds. Adjust labels with `con_chatStyle` and Quake Live avatars and flags with `con_chatIcons`.
- On Quake III Arena servers, type `:smile:` in chat to show an emoji. Run `emojilist` or `emojilist 2` to browse the available codes. Set `cg_drawEmojis 0` to display plain text.
- Updated the Quake Zero base to `4.2.0-preview-1` through `010720b`. Set `cl_pauseMusic 1` to pause music during matches. The benchmark now reports what limits the frame rate.
- On Quake III Arena servers, set `cl_q3aCmdMode 1` to send a packet as soon as a movement command starts, stops or changes direction on either horizontal axis. The default (`0`) keeps the regular packet schedule. Both modes keep the 4 ms movement step above 250 FPS or with no FPS limit.
- Run `inputlatency 3000` and move the mouse in game to measure input processing over 3,000 frames. The console reports the time from mouse events to input reads, movement commands and the start of drawing. Vulkan also reports CPU time spent waiting for fences and acquiring images. These measurements exclude display latency.
- Set `cg_deadBodyFilter 1` to hide bodies and their effects. To give bodies the invisibility shader, leave the filter off and set `cg_deadBodyInvisible 1`. Armed players on the end-of-match screen keep their normal appearance. Both options default to off.
- Set `cg_damageBorder 1` for a solid red frame when taking damage or `2` for a vignette that shows the direction of the hit. Adjust the frame width with `cg_damageBorderWidth`, the vignette size with `cg_damageBorderScale`, and the opacity and fade time in milliseconds with `cg_damageBorderAlpha` and `cg_damageBorderTime`. The default (`0`) hides the border.
- Quake Zero `4.1.0` added a seven-scenario Vulkan and OpenGL benchmark, five OBS overlays in Streamer Mode and named crosshair presets. Press F2 during demo playback to open settings.
- Use `cg_smoothPlayers` to smooth other players' movement, `cg_drawScoreGap` to show the score difference in FFA and Duel, and `cg_railCenter 1` to center the Railgun beam with `cg_drawGun 0`. The main client can predict Lightning Gun and Railgun hit sounds with `cg_predictHitBeep 1`. Quake III Arena keeps its separate `cg_predictHitscan` setting.
- Adjust 2D item brightness with `cg_simpleItemsBrightness` and distant texture sharpness with `r_textureSharpness`. Set `r_hdIcons 1` and run `vid_restart` for higher-resolution icons. Fixed HUD colors after Vulkan bloom and applied `cg_lightningColor` to all Lightning Gun styles.
- Windows builds now enable `r_smp` by default. Audio mixing and Steam voice capture run off the main thread. Map loading uses libdeflate and allocates memory as needed. The default and maximum `rate` increased from 25,000 to 50,000 bytes per second.

## 0.0.2-beta-2 (2026-12-30)

- In Quake III Arena, returning from spectator mode now resets torso frames when the previous player used a different animation table. This prevents the weapon from staying lowered until the next weapon switch.
- In Freeze Tag, the client ignores stale local shots and skips weapon fire prediction while a spectator selects a player to follow.
- On Quake III Arena servers, round-specific team markers clear when the Freeze Tag score changes. All team markers and pending death markers clear when Clan Arena warmup ends.

## 0.0.2-beta-1 (2026-12-29)

- QLA and Quake Zero can now share a folder in either installation order. Both clients use the same SDL3 library and Quake Live data. QLA keeps its game modules and assets in `baseqz/qla/` and uses separate renderer and game libraries.
- Outside Steam, QLA moves legacy `baseq3/` files into `baseqz/` and preserves conflicting files with a `.baseq3` suffix. The original Steam installation keeps its `baseq3/` folder. Quake III Arena packs stay in `q3a/`.
- QLA saves settings and bindings in `baseqz/qlaconfig.cfg` and `baseqz/qlarepconfig.cfg` by default. On first launch without an existing QLA profile, it copies Quake Zero's `qzconfig.cfg` and `repconfig.cfg`. Later changes stay separate. QLA now writes console logs to `baseqz/qla-console.log`.
- Use QLA Launcher 1.0.7 or later for the new folder layout. If an older launcher fails to check for updates, close the game and launcher, then replace only the launcher executable with the [latest version](https://github.com/diwoq/QLA-Launcher/releases/latest). Keep `launcher.json` and all game files.

## 0.0.2 (2026-12-29)

- Under **Settings → Video**, set `cg_drawBrightItems 1` for solid colors on 3D pickups and flags or `2` for animated highlights. Use `cg_brightWeaponsShader 1` or `2` to choose the weapon style independently. Simple item icons stay unchanged.
- Adjust item outlines with `cg_brightItemsOutline`, `cg_brightItemsOutlineColor` and `cg_brightItemsOutlineEdge`. Weapon outlines now respect the alpha channel in `cg_brightWeaponsOutlineColor`.
- Ammo matches its weapon by default. To customize colors and opacity, save a palette as `baseq3/brightitems/my.cfg`, set `cg_brightItemsConfig my` and run `vid_restart`. The weapon preview also uses the palette. The [English](docs/Guides.md) and [Russian](docs/Guides.ru.md) guides list all 59 entries and show how to reuse OSP2-BE `beinfo.cfg` colors.
- Set `cg_drawBrightGrenades 1` to apply the Bright Weapons player selection, shader and outline to grenades. Grenades keep their existing colors and use the grenade launcher's opacity. If the server omits the owner, select all three player groups (`cg_drawBrightWeapons 7`) to highlight grenades while playing.
- **Settings → Weapons → Plasma Style** now includes **Square** (`cg_plasmaStyle 3`) and **Pre-Alpha** (`4`). Pre-Alpha adds pink plasma bolts and explosions. Predicted Q3A bolts now follow the selected style.
- Q3A now recognizes Team Arena item slots 37–46, including the neutral flag, while keeping OSP green armor in slot 36. Fixed rune lookup and the missing neutral flag icon on the Q3A scoreboard.
- Q3A loading screens and the Esc menu now show the Quake Arena logo by [prismatic_fox](CREDITS.md) on a black honeycomb header. The loading header is 75% opaque. The Esc menu keeps custom backgrounds, colors and logos from `ui/ingame.menu`.
- The Q3A scoreboard now shows a static OSP2-BE banner without the extra Quake Arena logo.
- Fixed a Vulkan issue where the first HUD element could reuse a scene texture after the Quake Live bloom pass.

## 0.0.1-alpha-24 (2026-12-29)

- HUD edge markers show off-screen teammates even when teammate POIs and sprites are disabled. Use `cg_drawHudMarkers 0` to hide them or adjust their size with `cg_hudMarkerMinSize` and `cg_hudMarkerMaxSize`. On supported Q3A maps, markers can use team location reports when exact positions are unavailable.
- HUD chat now shows player messages by default. Set `cg_chatServerMessages 1` to include server messages. Use `cg_ignoreServerMessages` to hide selected messages in both chat and the console. For example, `3` hides killer health and armor reports and “chat fragged” messages. See `man cg_ignoreServerMessages` for all options.
- Set `cg_drawCenterMessages 0` to hide server messages in the center of the screen or `cg_conObituaries 0` to hide console obituaries while keeping the HUD kill feed.
- Q3A loading screens now show map previews when available. Loading screens and scoreboards use Q3A artwork.
- Q3A announcer settings now cover lead changes, ties and rewards sent as sound events by OSP.
- In Q3A, use `+wstats` for weapon stats. `+acc` no longer sends Quake Live accuracy requests. Run `man cg_damagePlumsWeapons` for weapon values and an example.
- Run `voipmute` to list players and their voice mute status. Use `voipmute 3`, `voipunmute 3` or `clientmute 3` to mute, unmute or toggle player 3's voice. QLA saves voice mutes in `voipfilter.txt` by name in Q3A and by Steam ID in Quake Live.
- In Q3A, bind **Ready** and **Unready** separately under **Input**. The `help` command now goes to the server. Use `man` for local command and cvar help.
- With OSP2-BE zoom (`cg_zoomScaling 2`), `cg_fov` and `cg_zoomFov` now accept values from 1 to 160 and keep them across restarts. Set `cg_fovAspect 0` for horizontal FOV or `1` to adjust from a 4:3 reference.
- On Windows, set `in_minimize "CTRL+SHIFT+M"` to minimize and restore QLA with a global shortcut. Modifier-only shortcuts such as `CTRL+SHIFT` also work. Punctuation shortcuts keep the same physical keys across keyboard layouts. Set `in_minimize ""` to disable the shortcut.
- On Windows and Linux, QLA tells the launcher whether the game had focus when it quit.

## 0.0.1-alpha-23 (2026-12-27)

- Set `cg_zoomScaling 2` or choose **OSP2-BE** under **Zoom Scaling** for smooth zoom with automatic mouse sensitivity. This mode uses the current zoom FOV and screen aspect ratio and ignores `cg_zoomSensitivity`. Quake Live remains the default.

## 0.0.1-alpha-22 (2026-12-27)

- Use `mute` to list player IDs and mute status. `mute 3` hides player 3's public, team and private messages and silences their chat beeps. `unmute 3` restores them. QLA remembers these settings across sessions. Server admins can use `cmd mute 3` and `cmd unmute 3` for server-wide moderation.
- In Q3A, use `mutetasks 3` and `unmutetasks 3` to control a player's Team Tasks markers separately from chat. A green dot on a teammate's scoreboard portrait means QLA has received a valid marker from them. Use `teamTaskClients` to check the list.
- Set `cg_drawScoreboardID 1` to show player IDs on scoreboard portraits, including in duels.
- Add **Weapon Stats** in the HUD editor to position and scale the Q3A `+wstats` panel.
- Fixed text spacing and alignment for animated OSP names across Q3A fonts.
- Q3A now completes delayed stats requests even if you release `+scores` quickly and retries after timeouts.
- Automatic OSP demo recording now waits for the server's `record` command so warmups, timeouts and round countdowns don't trigger a recording.

## 0.0.1-alpha-21 (2026-12-27)

- Use `download cpm1a` or `dlmap cpm1a` to download a Quake III Arena map from [ws.q3df.org](https://ws.q3df.org/). QLA checks the archive for the requested map and saves it as `q3a/map_cpm1a.pk3` in your profile. Use `download -` to cancel.
- QLA records and plays Quake III Arena demos using the server's protocol (68 or 71). Use `record` and `stoprecord` for manual recording or set `cl_autoRecordDemo 1` for automatic recording.
- On OSP servers, `cg_q3aAutoAction` controls what QLA saves for each match. Add the values for a text report in `stats/` (1), a final scoreboard screenshot (2) and a demo (4). Set it to `7` for all three. Team stats (8) and all-player stats (16) are also available. Quake Live keeps its own `cg_autoAction` setting.
- The Q3A server settings panel shows the game mode, match limits, movement physics, lag compensation and mod when available. It recognizes Freeze Tag and shows round limits for Clan Arena and capture limits for CTF.
- Fixed Q3A warmup timers and added a spoken countdown for Clan Arena. When a server omits the top two player names, the HUD uses your name if you lead or share the lead and labels missing names **Leader** or **Runner-up**.
- Q3A key and mouse button holds now use SDL event timestamps. Button and weapon changes follow the regular packet schedule.
- Fixed Q3A air braking. Movement prediction now respects OSP movement locks and explicit `pmove_fixed` settings. On Q3MSK servers, it also follows the server's water movement and overbounce rules.
- Q3A collision checks skip irrelevant entities, and prediction errors are no longer printed twice. Player colors and outline settings are prepared once per view.

## 0.0.1-alpha-20 (2026-12-25)

- Updated the Quake Zero base to `4.1.0-beta-1`. On Quake Live servers, commands stay on 4 ms steps above 250 FPS even with `cl_cmdPerFrame 1`, so air acceleration and footsteps stay correct. Jumping or firing right after picking up armor or Mega no longer drops the pickup sound and announcement, and the jump or shot sound no longer plays twice. Damage to several enemies shows a separate total for each player. With Damage Colors, **Yellow From**, **Orange From** and **Red From** set the damage where each color starts (`cg_damagePlumYellow`, `cg_damagePlumOrange`, `cg_damagePlumRed`). Chat text uses the size chosen in the HUD editor. The scoreboard keeps your own row on screen. The crosshair preview can use a chosen background. **Highlight Your Kills** can use a green border for enemy kills, red for deaths and team kills, and gray for suicides (`cg_obituaryHighlight 2`). The update notice shows the release name. On Quake Zero servers, the client reads the server version from `qz` when that key is present.
- On Quake III Arena servers, `cl_timeNudge` now ranges from `-30` to `30`, and `cl_autoNudge` can set the nudge as a fraction of median ping. Other players interpolate between snapshots, including when `cg_smoothClients` is 0. At `com_maxfps` 125 or 250 they follow the current command time. Above that they follow the current frame time, so movement stays smooth.
- On Quake III Arena servers, console prints keep `^` digit and `^` letter color codes inside a nickname, so the name is no longer painted entirely in the color of its first code.
- The lightning gun beam, impact, muzzle flash, light and fire sound appear only after the weapon is ready to fire. Holding attack while the shaft is still raising no longer draws those effects early.
- On Quake III Arena servers, a predicted pickup stays hidden until the item respawns. The later server event no longer plays the pickup sound and message a second time.
- Game releases no longer include launcher files. Download the launcher from [QLA Launcher](https://github.com/diwoq/QLA-Launcher/releases/latest).

## 0.0.1-alpha-19 (2026-12-24)

- Mouse and keyboard are sampled after the FPS wait, and Steam, Discord, Workshop and other background work run after the frame is drawn. Input stays closer to the picture on screen.
- On Quake III Arena servers, a joining player keeps their name on the scoreboard. The score column shows `connecting`, and ping is hidden instead of `-1`.
- On Quake III Arena servers, grenades, rockets and BFG shots draw a quad shell when the server marks the missile with quad.

## 0.0.1-alpha-17 (2026-12-24)

- On Quake III Arena servers, client time now follows the classic Quake3e clock. Shots stay aligned with the frame already on screen, and other players keep interpolating between snapshots when `cg_smoothClients` is 0.
- Above 250 FPS, Q3A commands still use 4 ms steps, so strafe, jump and acceleration match 250 FPS. Extra frames update the view angles and leave the leftover movement for the next 4 ms command.

## 0.0.1-alpha-16 (2026-12-23)

- Updated the Quake Zero base to `4.0.1`. This includes the air-acceleration fix for `cl_cmdPerFrame`, the invisible LG beam with some `cg_lightningColor` values, `cg_santaHats`, hidden taunt animations when `cg_allowTaunt` is 0, `%` and quotes in chat, a console input line that stays visible, `/rcon` on the current match server, `/serverinfo` in online games, and Workshop gibs on every server.
- On Quake III Arena servers, shots now use the frame already on screen, and other players interpolate between snapshots when `cg_smoothClients` is 0.
- The Q3A scoreboard now shows teammate powerups in team games. Spectators see powerups for every player, including non-team modes.

## 0.0.1-alpha-12 (2026-12-21)

- On Quake III Arena servers running OSP, hold `+wstats` to see weapon accuracy, kills, deaths, damage and pickups for yourself or the player you follow. Choose one of four positions under **HUD → Quake III Arena → Weapon Stats Position** (`cg_statsPosition 1–4`). The panel opens automatically at match end unless you set `cg_wstatsAuto 0`.
- Q3A teammate health and armor now use the latest team overlay data. When those values are unavailable, player markers remain visible without stale health bars. Servers that omit starting health now default to 100 for the HUD.
- Fixed the spectator HUD when switching between free flight and following a player in OSP Freeze Tag. Crosshair names now also work on frozen opponents.
- Q3MSK Freeze Tag servers now receive automatic freeze status requests during play. The `cg_freezeGetDstatus` setting has been removed.
- Set `cg_freezeSoundFix 1` or enable **Sound → Quake III Arena → Freeze Sound Fix** to replace the Tank Jr. jump sound used for thawing on some Q3A Freeze Tag servers with a dedicated thaw sound. This option is off by default.
- Q3A team pings now align with players, frozen bodies, flag carriers and items as they come into view. Overhead and screen-edge markers share the same position, and ping labels keep their alignment at fractional scales.
- Q3A kill feed names now use the OSP CA roster team, so eliminated players keep red or blue colors. OSP color codes are stripped from those names.

## 0.0.1-alpha-11 (2026-12-20)

- Freeze Tag scoreboards now show each team's total scores and thaws in the header during play and at match end.
- OSP frozen bodies now use the same teammate and enemy ice colors as Quake Live.
- Fixed portal camera roll on Quake III Arena servers.

## 0.0.1-alpha-10 (2026-12-20)

- Added the redesigned QLA Launcher 1.0.0 and refreshed game icons. Existing launchers receive the transition build through the regular game update. Future launcher updates come from [QLA Launcher](https://github.com/diwoq/QLA-Launcher/releases/latest).

- Fixed a protocol 71 voice packet parsing bug that could cause the client to interpret audio data as server commands.
- Added optional voice activation with pre-roll and a configurable delay after speech ends or you release the push-to-talk key. Use `bind v +voice` for both QL and Q3A protocol 71.
- Added per-player mute and volume controls for Opus voice chat. Team voice now follows team changes while you speak.
- Improved microphone recovery after sound restarts and playback during packet loss. The mixer now supports up to 64 simultaneous voices and can lower game and music volume while others speak.

## 0.0.1-alpha-9 (2026-12-19)

- Fixed death markers and team pings while frozen or following another player. A team ping marking a death no longer overlaps the teammate's skull icon.
- Fixed the missing spectator HUD when following a player on a Q3A server.

## 0.0.1-alpha-8 (2026-12-19)

- When no local `qlaconfig.cfg` exists, QLA can now import missing settings from the most recently updated Steam profile.
- Updated the launcher's download links to follow the repository rename.
- Automated signed releases when the QLA version changes.

## 0.0.1-alpha-7 (2026-12-18)

- Added support for joining Excessive Plus servers and downloading their packages.
- Verified Q3A map downloads now go into the profile's `q3a` folder.
- The launcher now keeps updates and imports in one window and asks before upgrading a local installation.
- Added launcher and platform download buttons to the release notes.
- Updated the Quake Zero base to `4.0.0-preview-4`, including additional checks for map and image data.

## 0.0.1-alpha-6 (2026-12-18)

- Added a Windows x64 launcher that installs QLA and checks for updates.
- The launcher verifies a signed release manifest before installing updates.

## 0.0.1-alpha-5 (2026-12-18)

- Added a team ping wheel for Q3A. Teammates using OSP2-BE can see the same marks, and the camera stays still while the wheel is open.
- Added support for apostrophes in Q3A map download names.
- Fixed HUD stretching while the join menu captures input.
- Removed the gray placeholder shown when a Q3A round icon was missing.

## 0.0.1-alpha-4 (2026-12-17)

- QLA now connects using the protocol the Q3A server responds with.
- Added outgoing Opus voice chat on Q3A protocol 71.
- Restored server name colors in the server browser.
- Stopped playing Quake Live item pickup announcements on Q3A servers.
- Split Windows and Linux downloads into separate versioned archives and included Q3A setup instructions.

## 0.0.1-alpha-3 (2026-12-16)

- Moved client settings to `qlaconfig.cfg`. On first use, QLA copies settings from `qzconfig.cfg` if available and leaves the original intact.
- Disabled hitscan and missile prediction by default on Q3A servers.
- Fixed local team tracking in Freeze Tag and limited frozen status icons to frozen players.
- Added support for plus signs in Q3A map download names.

## 0.0.1-alpha-2 (2026-12-16)

- Combined Quake Live and Q3A servers in one browser with saved game filters, game icons and separate map previews.
- Added a dedicated Q3A connection and loading screen and enabled team changes from the Escape menu.
- Moved Q3A packages into a separate `q3a` folder and added startup checks for the stock game files.
- Fixed connections to pure Q3A servers that send an empty `sv_paks` list.
- Excluded classic OSP archives from automatic downloads. Maps available only in those archives must be installed locally.

## 0.0.1-alpha-1 (2026-12-16)

- Introduced the QLA client name and independent version numbering. The client also records its Quake Zero revision for diagnostics.
- Kept compatibility with existing server discovery and Quake Live links.
