# QLA changelog

Dates follow the tagged commits. For alpha-1 through alpha-3, which have no local tags, dates follow the commits that set the version.

## 0.0.1-alpha-19 (2026-12-24)

- Mouse and keyboard are sampled after the FPS wait, and Steam, Discord, Workshop and other background work run after the frame is drawn. Input stays closer to the picture on screen.
- On Quake III Arena servers, a joining player keeps their name on the scoreboard. The score column shows `connecting`, and ping is hidden instead of `-1`.
- On Quake III Arena servers, grenades, rockets and BFG shots draw a quad shell when the server marks the missile with quad.
- On Quake III Arena servers, console prints keep `^` digit and `^` letter color codes inside a nickname, so the name is no longer painted entirely in the color of its first code.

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
