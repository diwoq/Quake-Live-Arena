# What's new

Short notes for players. The full changelog is in CHANGELOG.md.

## Unreleased

- Open the console to see chat on the right. Use `con_chat 0` to hide it or `con_chatWidth 0.4` to give chat 40% of the width
- On Q3A servers, try `:smile:` in chat and run `emojilist` to see the available codes
- Quake Zero 4.2.0-preview-1 adds `cl_pauseMusic 1` to pause music during matches
- On Q3A servers, try `cl_q3aCmdMode 1` to send movement changes sooner while keeping the same physics
- Run `inputlatency 3000` and move the mouse in game to check input timing in the console
- Hide bodies with `cg_deadBodyFilter 1` or give them the invisibility effect with `cg_deadBodyInvisible 1`
- Choose a solid damage frame with `cg_damageBorder 1` or see where hits came from with `cg_damageBorder 2`
- Quake Zero 4.1.0 brings a Vulkan and OpenGL benchmark, named crosshair presets and five OBS overlays
- Show the score gap in FFA and Duel with `cg_drawScoreGap 1` and open settings during demos with F2

## 0.0.2-beta-2

- Your weapon returns to its normal position after spectating another player in Quake III Arena
- Pressing fire to follow a player in Freeze Tag no longer plays a stray shot sound
- Old team markers clear between Freeze Tag rounds and after Clan Arena warmup

## 0.0.2-beta-1

- Install QLA and Quake Zero in the same folder in either order and share Quake Live data
- QLA now uses `baseqz/` and keeps the original Steam `baseq3/` folder intact
- A new QLA profile starts with your Quake Zero settings and bindings, then saves changes separately
- Use QLA Launcher 1.0.7 or later. If updates fail, close both apps and replace only the [launcher](https://github.com/diwoq/QLA-Launcher/releases/latest)

## 0.0.2

- Choose solid or animated pickups, flags and weapons under **Settings → Video** and adjust item and weapon outlines separately
- Customize colors and opacity or reuse OSP2-BE colors with the [palette guide](docs/Guides.md)
- Set `cg_drawBrightGrenades 1` to apply Bright Weapons settings to grenades while keeping their colors
- Try **Pre-Alpha** for pink plasma bolts and explosions or choose **Square** under **Settings → Weapons → Plasma Style**
- Predicted Q3A plasma bolts now match the selected style
- Q3A now recognizes Team Arena runes and shows the neutral flag on the scoreboard
- Q3A loading screens and the Esc menu now show the Quake Arena logo on a dark honeycomb background
- The Q3A scoreboard now has a static OSP2-BE banner
- Fixed incorrect HUD textures with Quake Live bloom enabled in Vulkan

## 0.0.1-alpha-24

- Find off-screen teammates with HUD edge markers even with teammate POIs off (`cg_drawHudMarkers`)
- Set `cg_chatServerMessages 1` to bring server messages back to HUD chat
- Use `cg_ignoreServerMessages 3` to hide killer stats and “chat fragged” messages
- Hide center messages with `cg_drawCenterMessages 0` or console obituaries with `cg_conObituaries 0`
- See map previews while loading Q3A maps and new Q3A artwork on scoreboards
- Q3A announcer settings now cover more OSP lead, tie and reward sounds
- Use `voipmute 3` and `voipunmute 3` to control player 3's voice across sessions
- Bind **Ready** and **Unready** separately in Q3A
- In Q3A, use `help` for server help and `man` for local help
- Set normal and zoom FOV up to 160 in OSP2-BE zoom mode
- On Windows, try `in_minimize "CTRL+SHIFT+M"` to minimize and restore QLA

## 0.0.1-alpha-23

- Choose **OSP2-BE** under **Zoom Scaling** for automatic zoom sensitivity (`cg_zoomScaling 2`)

## 0.0.1-alpha-22

- Use `mute 3` and `unmute 3` to hide or restore player 3's chat across sessions
- Mute Q3A Team Tasks markers separately with `mutetasks 3`
- Green dots on the scoreboard identify teammates who have sent a valid marker
- Show player IDs on scoreboard portraits with `cg_drawScoreboardID 1`
- Move and resize the Q3A Weapon Stats panel in the HUD editor
- Fixed spacing for animated OSP names
- Quick scoreboard taps now trigger Q3A stats requests more reliably
- Fixed premature automatic demo recording on OSP servers

## 0.0.1-alpha-21

- Download Q3A maps from the console with `download mapname`
- Record and play Q3A demos on protocols 68 and 71
- Save OSP match demos, scoreboard screenshots and stats with `cg_q3aAutoAction 7`
- Q3A server settings show match limits, physics, lag compensation and mod
- Fixed Q3A warmup timers and added a spoken Clan Arena countdown
- HUD labels for missing Q3A leader names
- More accurate Q3A key and mouse button timing
- Q3A movement fixes for air braking, OSP and Q3MSK

## 0.0.1-alpha-20

- Updated to Quake Zero 4.1.0-beta-1
- Q3A time nudge and player interpolation
- Smooth Q3A player movement above 250 FPS
- Lightning effects wait until the shaft is ready
- Predicted Q3A pickups stay hidden until they respawn
- Pickup sound and announcement fix
- Separate damage numbers per enemy
- HUD chat size, scoreboard row and kill feed colors
- Crosshair preview background
- Launcher downloads from QLA Launcher

## 0.0.1-alpha-19

- Lower input delay
- Connecting players on the Q3A scoreboard
- Quad shells on Q3A grenades, rockets and BFG

## 0.0.1-alpha-17

- Improved shooting and player interpolation

## 0.0.1-alpha-16

- Updated to [Quake Zero 4.0.1](https://github.com/foressssst/quakezero/releases#release-v4.0.1)
- Q3A hit registration and player interpolation
- Teammate powerups on the Q3A scoreboard

## 0.0.1-alpha-15

- Updated to [Quake Zero 4.0.0](https://github.com/foressssst/quakezero/releases#release-v4.0.0)
- cg_predictMissiles replaced with ch_predictLocalProjectiles

## 0.0.1-alpha-12

- Restored +wstats
- Weapon Stats Position: HUD → Quake III Arena
- Teammate health and armor fix
- Spectator HUD fix
- Frozen player names
- Freeze Tag status fix
- Freeze sound fix: cg_freezeSoundFix 1, Sound → Quake III Arena
- Team task visual fix
- Kill feed team colors fix

## 0.0.1-alpha-11

- Freeze Tag team totals
- OSP frozen body colors
- Portal camera fix

## 0.0.1-alpha-10

- QLA Launcher 1.0.0
- Voice chat packet fix
- Voice activation
- Per-player mute and volume
- Voice chat playback fixes

## 0.0.1-alpha-9

- Death marker and team ping fix
- Spectator HUD fix

## 0.0.1-alpha-8

- Steam profile settings import

## 0.0.1-alpha-7

- Excessive Plus server support
- Q3A map download folder fix

## 0.0.1-alpha-6

- Windows launcher

## 0.0.1-alpha-5

- Q3A team ping wheel
- Join menu HUD fix

## 0.0.1-alpha-4

- Q3A protocol detection
- Q3A voice chat
- Server browser color fix
- Q3A pickup announcement fix

## 0.0.1-alpha-3

- Settings moved to qlaconfig.cfg
- Q3A prediction defaults
- Freeze Tag team and status fix

## 0.0.1-alpha-2

- Combined QL and Q3A server browser
- Q3A connect and team menu
- Q3A game folder
- Pure Q3A server connect fix

## 0.0.1-alpha-1

- QLA client
