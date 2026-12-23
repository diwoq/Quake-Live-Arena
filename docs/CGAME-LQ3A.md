# Реестр отличий cgame_lq3a от cgame_q3a

`cgame_lq3a` обслуживает протокол 43 (Quake III Arena 1.16n). Модуль собирается из тех же исходников, что и `cgame_q3a`: флаг `CGAME_Q3A` включает профиль Q3A, флаг `CGAME_LQ3A` включает раскладку 1.16. Сервер QLA остаётся на протоколе 91. Загрузка QVM, X-Mod и клиентских PK3 Nemesis в эту итерацию не входят.

При изменении поведения добавляйте в реестр отличие от `cgame_q3a`, источник правил и статус игровой проверки.

## Обмен с сервером 1.16n

Движок подключается текстовым `connect` без Huffman, ведёт netchan со scramble и без XOR протокола 68, читает несжатый bitstream. `clientNum` берётся из `ps.clientNum` первого валидного snapshot. Pure-ответ — команда `cl_paks` без `serverId`: контрольные суммы архивов `checksum`, без итогового свёрнутого значения протокола 68. Для входа достаточно `pak0.pk3` в `q3a/`.

В `userinfo` протокола 43 уходят только ключи клиента 1.16n: `name`, `rate`, `snaps`, `model`, `headmodel`, `color1`, `color2`, `handicap`, `teamtask`, `sex`, `cl_anonymous`, `password`, `cg_predictItems`, `teamoverlay` и `cl_guid`. Ключи QL и OSP (`qla`, `xh`, `osp_client`, `cg_damagePlums*`, `cg_autoHop` и остальные) на этот протокол не ставятся. Тот же набор используется при последующих командах `userinfo`. Смена `cg_damagePlum` и `cg_damagePlumsWeapons` на протоколе 43 не вызывает повторную отправку `userinfo`: этих ключей в строке нет, а без обновления учёта клиент слал бы команду каждый кадр и получал `Client command overflow`.

В snapshot протокола 43 после полей `playerState` нет общего бита «массивы изменились»: секции `stats`, `persistant`, `ammo` и `powerups` пишутся всегда, у каждой свой бит изменения. Клиент читает эти четыре секции без вступительного бита, иначе разбор packet entities съезжает и обрывается на конце сообщения.

## Игровые данные

| Область | Поведение в cgame_lq3a | Код |
|---|---|---|
| Configstrings | `CS_GAME_VERSION` читается из слота 12 и ожидается `baseq3-1`. `CS_FLAGSTATUS` — слот 15, `CS_ITEMS` — 27, `CS_MODELS` — 32. | [cg_main.c](../code/cgame/cg_main.c) |
| Таблица счёта | Строка `scores` содержит 6 полей на игрока: client, score, ping, time, scoreFlags, powerups. | [cg_servercmds.c](../code/cgame/cg_servercmds.c) |
| Команда | Строка `tinfo` содержит 6 полей на игрока: client, location, health, armor, weapon, powerups. | [cg_servercmds.c](../code/cgame/cg_servercmds.c) |
| Nemesis | Promode включается только если в `CS_SERVERINFO` есть `nms_proMode`. Тогда режим читается из слота 17. На чужих серверах слот 17 не считается Promode. | [cg_servercmds.c](../code/cgame/cg_servercmds.c) |
| Freeze Tag | Режим определяется по `g_gametype` (`GT_FREEZE`), `freezelimit` или `g_gameMod` = 1 у NoGhost. OSP CS 873 не используется. | [cg_servercmds.c](../code/cgame/cg_servercmds.c), [bg_public.h](../code/game/bg_public.h) |
| NoGhost | Сервер опознаётся по ключу `g_gameMod` в `CS_SERVERINFO`. Клиентские PK3 NoGhost не загружаются. | [cg_servercmds.c](../code/cgame/cg_servercmds.c) |
| OSP/q3msk | Расширения протоколов 68/71 на первом срезе не обязательны. Физика остаётся baseq3, пока сервер не опознан как Nemesis. | [cg_servercmds.c](../code/cgame/cg_servercmds.c) |

Игровая проверка на vanilla 1.16, Nemesis и NoGhost ожидается.
