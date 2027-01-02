# Bright Weapons & Bright Items

[English](Guides.md) / **Русский** · [Instant Replay](#instant-replay)

**[Скачать полную палитру (59 записей)](https://github.com/diwoq/Quake-Live-Arena/raw/refs/heads/main/content/pak01/brightitems/default.cfg)** · [Список по категориям](#стандартные-цвета)

Сохраните файл как `baseqz/brightitems/custom.cfg` и измените нужные цвета. Если папки `brightitems` нет, создайте её.

## Своя палитра

Можно начать и с пустого файла. Укажите только то, что хотите перекрасить. Например, сделайте рейлган и патроны к нему фиолетовыми, а мегу голубой с непрозрачностью 50%.

```cfg
weapon_railgun     0xAA44FFFF
ammo_slugs         0xAA44FFFF
item_health_mega   0x00FFFF80
```

В консоли включите подсветку 3D-предметов и оружия на карте и загрузите палитру.

```cfg
cg_simpleItems 0
cg_drawBrightItems 1
cg_drawBrightWeapons 8
cg_brightWeaponsShader 1
cg_brightItemsConfig custom
vid_restart
```

Для анимации задайте `cg_drawBrightItems 2` или `cg_brightWeaponsShader 2`. Чтобы подсветить оружие в руках, прибавьте к `8` нужные значения — `1` для своего, `2` для союзников, `4` для противников, `16` при наблюдении.

После правок выполняйте `vid_restart`. Для сброса выберите `cg_brightItemsConfig default` и снова выполните `vid_restart`.

## Цвет и прозрачность

В `0xRRGGBBAA` последние две цифры задают непрозрачность — `FF` для 100%, `80` для 50%, `00` для 0%. Без `AA` цвет непрозрачный. Оружие и патроны настраиваются отдельно. При повторе имени действует последняя корректная строка.

**OSP2-BE.** Скопируйте `beinfo.cfg` целиком в `baseqz/brightitems/custom.cfg` или вставьте отдельные строки в конец палитры. Поддерживаются оба формата.

```cfg
brightcolor_weapon_railgun #AA44FFFF;
brightcolor_item_health_mega 0 1 1 0.5;
```

## Стандартные цвета

[Все 59 записей в default.cfg](../content/pak01/brightitems/default.cfg)

<details>
<summary>Оружие (14)</summary>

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
<summary>Боеприпасы (13)</summary>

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
<summary>Броня (5)</summary>

```cfg
item_armor_shard             0x7DB047FF
item_armor_combat            0xFFFF00FF
item_armor_body              0xFF0000FF
item_armor_jacket            0x00FF00FF
item_spawnarmor              0xFFFFFFFF
```

</details>

<details>
<summary>Здоровье (4)</summary>

```cfg
item_health_small            0x00FF00FF
item_health                  0xFFFF00FF
item_health_large            0xFF8000FF
item_health_mega             0x2699F2FF
```

</details>

<details>
<summary>Усилители (6)</summary>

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
<summary>Руны (4)</summary>

```cfg
item_scout                   0xFFFF00FF
item_guard                   0xFF0000FF
item_doubler                 0x00E3F1FF
item_armorregen              0x00FF00FF
```

</details>

<details>
<summary>Используемые предметы (5)</summary>

```cfg
holdable_teleporter          0x00FFFFFF
holdable_medkit              0xFF0000FF
holdable_kamikaze            0xFF8000FF
holdable_portal              0x00E3F1FF
holdable_invulnerability     0xFFFF00FF
```

</details>

<details>
<summary>Флаги и кубы (5)</summary>

```cfg
team_CTF_redflag             0xFF0000FF
team_CTF_blueflag            0x0022FFFF
team_CTF_neutralflag         0xFFFFFFFF
item_redcube                 0xFF0000FF
item_bluecube                0x0022FFFF
```

</details>

<details>
<summary>Ключи (3)</summary>

```cfg
item_key_silver              0xC0C0C0FF
item_key_gold                0xFFD700FF
item_key_master              0xFFFFFFFF
```

</details>

---

# Instant Replay

Попали ракетой в воздухе? Нажмите клавишу сразу после фрага. Как в NVIDIA ShadowPlay, QLA сохранит последние секунды игры. Формат можно выбрать прямо в матче.

| Video Replay · MP4 | Demo Replay · Демка |
| --- | --- |
| Сохраните ролик в `videos/replays/`, чтобы поделиться им с друзьями. Если добавить оверлей **Instant Replay** в OBS, зрители автоматически увидят повтор на стриме. | Сохраните момент в `demos/`, чтобы пересмотреть его в игре или использовать для мувика. Записывать весь матч и искать нужный фрагмент не придётся. |
| **Save Replay Video** · `replay` | **Save Replay Demo** · `replaydemo` |

На серверах Quake III Arena доступна только запись демки.

## Как включить

Перед матчем откройте **Settings → Streaming**. Включите **Streamer Mode** для обоих форматов или **Replay Buffer**, если нужны только демки. В **Replay Length** выберите длительность от 5 до 60 секунд и назначьте клавиши для нужных форматов.

Те же настройки через CFG. В этом примере **F8** сохраняет последние 30 секунд как видео, а **F9** — как демку. Если клавиши уже заняты, замените их на свободные.

```cfg
seta cl_streamerMode 1
seta cl_replaySeconds 30
bind F8 "replay"
bind F9 "replaydemo"
```

**Только демки без Streamer Mode.** Если режим стримера выключен, достаточно включить буфер и назначить одну клавишу. Здесь буфер хранит 30 секунд, а **F9** сохраняет только последние 10.

```cfg
seta cl_replayBuffer 1
seta cl_replaySeconds 30
bind F9 "replaydemo 10"
```
