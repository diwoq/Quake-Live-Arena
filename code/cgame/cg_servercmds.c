/*
===========================================================================
Copyright (C) 1999-2005 Id Software, Inc.

This file is part of Quake III Arena source code.

Quake III Arena source code is free software; you can redistribute it
and/or modify it under the terms of the GNU General Public License as
published by the Free Software Foundation; either version 2 of the License,
or (at your option) any later version.

Quake III Arena source code is distributed in the hope that it will be
useful, but WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
GNU General Public License for more details.

You should have received a copy of the GNU General Public License
along with Quake III Arena source code; if not, write to the Free Software
Foundation, Inc., 51 Franklin St, Fifth Floor, Boston, MA  02110-1301  USA
===========================================================================
*/
#include "cg_local.h"
#include "../../ui/menudef.h"
#include "../ui/ui_shared.h"

typedef struct {
    const char* order;
    int taskNum;
} orderTask_t;

static const orderTask_t validOrders[] = {
    {VOICECHAT_GETFLAG, TEAMTASK_OFFENSE},
    {VOICECHAT_OFFENSE, TEAMTASK_OFFENSE},
    {VOICECHAT_DEFEND, TEAMTASK_DEFENSE},
    {VOICECHAT_DEFENDFLAG, TEAMTASK_DEFENSE},
    {VOICECHAT_PATROL, TEAMTASK_PATROL},
    {VOICECHAT_CAMP, TEAMTASK_CAMP},
    {VOICECHAT_FOLLOWME, TEAMTASK_FOLLOW},
    {VOICECHAT_RETURNFLAG, TEAMTASK_RETRIEVE},
    {VOICECHAT_FOLLOWFLAGCARRIER, TEAMTASK_ESCORT}};

static const int numValidOrders = ARRAY_LEN(validOrders);

static const char* cg_disableLoadoutCvarNames[WP_NUM_WEAPONS] = {
    NULL,
    "cg_disableLoadout_g",
    "cg_disableLoadout_mg",
    "cg_disableLoadout_sg",
    "cg_disableLoadout_gl",
    "cg_disableLoadout_rl",
    "cg_disableLoadout_lg",
    "cg_disableLoadout_rg",
    "cg_disableLoadout_pg",
    "cg_disableLoadout_bfg",
    "cg_disableLoadout_gh",
    "cg_disableLoadout_ng",
    "cg_disableLoadout_pl",
    "cg_disableLoadout_cg",
    "cg_disableLoadout_hmg",
};

static void CG_UpdateDisableLoadout(int loadout) {
    int disabled = atoi(CG_ConfigString(CS_DISABLE_LOADOUT));
    int starting = atoi(CG_ConfigString(CS_STARTING_WEAPONS));
    int i;

    for (i = WP_GAUNTLET; i < WP_NUM_WEAPONS; i++) {
        const char* name = cg_disableLoadoutCvarNames[i];

        if (!name) {
            continue;
        }
        if (!loadout || (disabled & (1 << i)) || (starting & (1 << (i - 1)))) {
            trap_Cvar_Set(name, "1");
        } else if (trap_Cvar_VariableValue(name) != 0.0f) {
            trap_Cvar_Set(name, "0");
        }
    }
}

static int CG_ValidOrder(const char* p) {
    int i;
    for (i = 0; i < numValidOrders; i++) {
        if (Q_stricmp(p, validOrders[i].order) == 0) {
            return validOrders[i].taskNum;
        }
    }
    return -1;
}

static void CG_ParseScores_Ffa(void) {
    int i, idx;

    cg.numScores = atoi(CG_Argv(1));
    if (cg.numScores > MAX_CLIENTS) {
        cg.numScores = MAX_CLIENTS;
    }
    cg.teamScores[0] = atoi(CG_Argv(2));
    cg.teamScores[1] = atoi(CG_Argv(3));

    memset(cg.scores, 0, sizeof(cg.scores));
    for (i = 0; i < cg.numScores; i++) {
        score_t *sp = &cg.scores[i];
        idx = i * 18 + 4;
        sp->client = atoi(CG_Argv(idx++));
        sp->score = atoi(CG_Argv(idx++));
        sp->ping = atoi(CG_Argv(idx++));
        sp->time = atoi(CG_Argv(idx++));
        sp->accuracy = atoi(CG_Argv(idx++));
        sp->impressiveCount = atoi(CG_Argv(idx++));
        sp->excellentCount = atoi(CG_Argv(idx++));
        sp->guantletCount = atoi(CG_Argv(idx++));
        sp->defendCount = atoi(CG_Argv(idx++));
        sp->assistCount = atoi(CG_Argv(idx++));
        sp->perfect = atoi(CG_Argv(idx++));
        sp->captures = atoi(CG_Argv(idx++));
        sp->alive = atoi(CG_Argv(idx++));
        sp->frags = atoi(CG_Argv(idx++));
        sp->deaths = atoi(CG_Argv(idx++));
        sp->bestWeapon = atoi(CG_Argv(idx++));
        sp->bestWeaponAccuracy = atoi(CG_Argv(idx++));
        sp->damageDone = atoi(CG_Argv(idx++));
        sp->net = sp->frags - sp->deaths;

        if (sp->client < 0 || sp->client >= MAX_CLIENTS) {
            sp->client = 0;
        }
        cgs.clientinfo[sp->client].score = sp->score;
        sp->team = cgs.clientinfo[sp->client].team;
    }
    CG_SetScoreboardSelection();
}

static int CG_ParseTeamPickups(int i, qboolean ctf) {
    teamPickups_t* p;
    int t;

    for (t = 0; t < 2; t++) {
        p = &cg.teamPickups[t];
        p->ra = atoi(CG_Argv(i++));
        p->ya = atoi(CG_Argv(i++));
        p->ga = atoi(CG_Argv(i++));
        p->mh = atoi(CG_Argv(i++));
        p->quad = atoi(CG_Argv(i++));
        p->bs = atoi(CG_Argv(i++));
        p->regen = atoi(CG_Argv(i++));
        p->haste = atoi(CG_Argv(i++));
        p->invis = atoi(CG_Argv(i++));
        if (ctf) {
            p->flag = atoi(CG_Argv(i++));
            p->medkit = atoi(CG_Argv(i++));
        }
        p->quadTime = atoi(CG_Argv(i++));
        p->bsTime = atoi(CG_Argv(i++));
        p->regenTime = atoi(CG_Argv(i++));
        p->hasteTime = atoi(CG_Argv(i++));
        p->invisTime = atoi(CG_Argv(i++));
        if (ctf) {
            p->flagTime = atoi(CG_Argv(i++));
        }
    }
    return i;
}

static void CG_ParseScores_Tdm(void) {
    int i, n;

    i = CG_ParseTeamPickups(1, qfalse);

    cg.numScores = atoi(CG_Argv(i++));
    if (cg.numScores > MAX_CLIENTS) {
        cg.numScores = MAX_CLIENTS;
    }
    cg.teamScores[0] = atoi(CG_Argv(i++));
    cg.teamScores[1] = atoi(CG_Argv(i++));

    memset(cg.scores, 0, sizeof(cg.scores));
    for (n = 0; n < cg.numScores && *CG_Argv(i); n++) {
        score_t *sp = &cg.scores[n];
        sp->client = atoi(CG_Argv(i++));
        sp->team = atoi(CG_Argv(i++));
        sp->team = CG_ValidTeam(sp->team);
        sp->score = atoi(CG_Argv(i++));
        sp->ping = atoi(CG_Argv(i++));
        sp->time = atoi(CG_Argv(i++));
        sp->frags = atoi(CG_Argv(i++));
        sp->deaths = atoi(CG_Argv(i++));
        sp->accuracy = atoi(CG_Argv(i++));
        sp->bestWeapon = atoi(CG_Argv(i++));
        sp->impressiveCount = atoi(CG_Argv(i++));
        sp->excellentCount = atoi(CG_Argv(i++));
        sp->guantletCount = atoi(CG_Argv(i++));
        sp->tks = atoi(CG_Argv(i++));
        sp->tkd = atoi(CG_Argv(i++));
        sp->damageDone = atoi(CG_Argv(i++));
        sp->net = sp->frags - sp->deaths;

        if (sp->client < 0 || sp->client >= MAX_CLIENTS) {
            sp->client = 0;
        }
        cgs.clientinfo[sp->client].score = sp->score;
    }
    cg.numScores = n;
    CG_SetScoreboardSelection();
}

static int CG_ParseScoreEntries_Ca(int i, int n) {
    if (n < 0 || n > MAX_CLIENTS) {
        n = 0;
    }
    for (; n < MAX_CLIENTS && *CG_Argv(i); n++) {
        score_t *sp = &cg.scores[n];
        sp->client = atoi(CG_Argv(i++));
        sp->team = atoi(CG_Argv(i++));
        sp->team = CG_ValidTeam(sp->team);
        sp->score = atoi(CG_Argv(i++));
        sp->ping = atoi(CG_Argv(i++));
        sp->time = atoi(CG_Argv(i++));
        sp->frags = atoi(CG_Argv(i++));
        sp->deaths = atoi(CG_Argv(i++));
        sp->accuracy = atoi(CG_Argv(i++));
        sp->bestWeapon = atoi(CG_Argv(i++));
        sp->bestWeaponAccuracy = atoi(CG_Argv(i++));
        sp->damageDone = atoi(CG_Argv(i++));
        sp->impressiveCount = atoi(CG_Argv(i++));
        sp->excellentCount = atoi(CG_Argv(i++));
        sp->guantletCount = atoi(CG_Argv(i++));
        sp->perfect = atoi(CG_Argv(i++));
        sp->alive = atoi(CG_Argv(i++));
        sp->net = sp->frags - sp->deaths;

        if (sp->client < 0 || sp->client >= MAX_CLIENTS) {
            sp->client = 0;
        }
        cgs.clientinfo[sp->client].score = sp->score;
    }
    return n;
}

static void CG_ParseScores_Ca(void) {
    cg.teamScores[0] = atoi(CG_Argv(2));
    cg.teamScores[1] = atoi(CG_Argv(3));

    memset(cg.scores, 0, sizeof(cg.scores));
    cg.numScores = CG_ParseScoreEntries_Ca(4, 0);
    CG_SetScoreboardSelection();
}

static void CG_ParseScores_Ca_Ext(void) {
    cg.numScores = CG_ParseScoreEntries_Ca(1, cg.numScores);
    CG_SetScoreboardSelection();
}

static void CG_ParseScores_Ctf(void) {
    int i, n;

    i = CG_ParseTeamPickups(1, qtrue);

    cg.numScores = atoi(CG_Argv(i++));
    if (cg.numScores > MAX_CLIENTS) {
        cg.numScores = MAX_CLIENTS;
    }
    cg.teamScores[0] = atoi(CG_Argv(i++));
    cg.teamScores[1] = atoi(CG_Argv(i++));

    memset(cg.scores, 0, sizeof(cg.scores));
    for (n = 0; n < cg.numScores && *CG_Argv(i); n++) {
        score_t *sp = &cg.scores[n];
        sp->client = atoi(CG_Argv(i++));
        sp->team = atoi(CG_Argv(i++));
        sp->team = CG_ValidTeam(sp->team);
        sp->score = atoi(CG_Argv(i++));
        sp->ping = atoi(CG_Argv(i++));
        sp->time = atoi(CG_Argv(i++));
        sp->frags = atoi(CG_Argv(i++));
        sp->deaths = atoi(CG_Argv(i++));
        sp->accuracy = atoi(CG_Argv(i++));
        sp->bestWeapon = atoi(CG_Argv(i++));
        sp->impressiveCount = atoi(CG_Argv(i++));
        sp->excellentCount = atoi(CG_Argv(i++));
        sp->guantletCount = atoi(CG_Argv(i++));
        sp->defendCount = atoi(CG_Argv(i++));
        sp->assistCount = atoi(CG_Argv(i++));
        sp->captures = atoi(CG_Argv(i++));
        sp->perfect = atoi(CG_Argv(i++));
        sp->alive = atoi(CG_Argv(i++));
        sp->net = sp->frags - sp->deaths;

        if (sp->client < 0 || sp->client >= MAX_CLIENTS) {
            sp->client = 0;
        }
        cgs.clientinfo[sp->client].score = sp->score;
    }
    cg.numScores = n;
    CG_SetScoreboardSelection();
}

static void CG_ParseScores_Ft(void) {
    int i, n;

    i = CG_ParseTeamPickups(1, qfalse);

    cg.numScores = atoi(CG_Argv(i++));
    if (cg.numScores > MAX_CLIENTS) {
        cg.numScores = MAX_CLIENTS;
    }
    cg.teamScores[0] = atoi(CG_Argv(i++));
    cg.teamScores[1] = atoi(CG_Argv(i++));

    memset(cg.scores, 0, sizeof(cg.scores));
    for (n = 0; n < cg.numScores && *CG_Argv(i); n++) {
        score_t *sp = &cg.scores[n];
        sp->client = atoi(CG_Argv(i++));
        sp->team = atoi(CG_Argv(i++));
        sp->team = CG_ValidTeam(sp->team);
        sp->score = atoi(CG_Argv(i++));
        sp->ping = atoi(CG_Argv(i++));
        sp->time = atoi(CG_Argv(i++));
        sp->frags = atoi(CG_Argv(i++));
        sp->deaths = atoi(CG_Argv(i++));
        sp->accuracy = atoi(CG_Argv(i++));
        sp->bestWeapon = atoi(CG_Argv(i++));
        sp->impressiveCount = atoi(CG_Argv(i++));
        sp->excellentCount = atoi(CG_Argv(i++));
        sp->guantletCount = atoi(CG_Argv(i++));
        sp->thaws = atoi(CG_Argv(i++));
        sp->tks = atoi(CG_Argv(i++));
        sp->tkd = atoi(CG_Argv(i++));
        sp->damageDone = atoi(CG_Argv(i++));
        sp->alive = atoi(CG_Argv(i++));
        sp->net = sp->frags - sp->deaths;

        if (sp->client < 0 || sp->client >= MAX_CLIENTS) {
            sp->client = 0;
        }
        cgs.clientinfo[sp->client].score = sp->score;
    }
    cg.numScores = n;
    CG_SetScoreboardSelection();
}

static void CG_ParseScores_Rr(void) {
    int n, idx;

    cg.numScores = atoi(CG_Argv(1));
    if (cg.numScores > MAX_CLIENTS) {
        cg.numScores = MAX_CLIENTS;
    }
    cg.teamScores[0] = atoi(CG_Argv(2));
    cg.teamScores[1] = atoi(CG_Argv(3));

    idx = 4;
    memset(cg.scores, 0, sizeof(cg.scores));
    for (n = 0; n < cg.numScores; n++) {
        score_t *sp = &cg.scores[n];
        sp->client = atoi(CG_Argv(idx++));
        sp->score = atoi(CG_Argv(idx++));
        sp->roundScore = atoi(CG_Argv(idx++));
        sp->ping = atoi(CG_Argv(idx++));
        sp->time = atoi(CG_Argv(idx++));
        sp->frags = atoi(CG_Argv(idx++));
        sp->deaths = atoi(CG_Argv(idx++));
        sp->accuracy = atoi(CG_Argv(idx++));
        sp->bestWeapon = atoi(CG_Argv(idx++));
        sp->bestWeaponAccuracy = atoi(CG_Argv(idx++));
        sp->damageDone = atoi(CG_Argv(idx++));
        sp->impressiveCount = atoi(CG_Argv(idx++));
        sp->excellentCount = atoi(CG_Argv(idx++));
        sp->guantletCount = atoi(CG_Argv(idx++));
        sp->defendCount = atoi(CG_Argv(idx++));
        sp->assistCount = atoi(CG_Argv(idx++));
        sp->perfect = atoi(CG_Argv(idx++));
        sp->captures = atoi(CG_Argv(idx++));
        sp->alive = atoi(CG_Argv(idx++));
        sp->net = sp->frags - sp->deaths;

        if (sp->client < 0 || sp->client >= MAX_CLIENTS) {
            sp->client = 0;
        }
        cgs.clientinfo[sp->client].score = sp->score;
        sp->team = cgs.clientinfo[sp->client].team;
    }
    cg.numScores = n;
    CG_SetScoreboardSelection();
}

static void CG_ParseScores_Race(void) {
    int i, n;

    cg.numScores = atoi(CG_Argv(1));
    if (cg.numScores > MAX_CLIENTS) {
        cg.numScores = MAX_CLIENTS;
    }

    i = 2;
    memset(cg.scores, 0, sizeof(cg.scores));
    for (n = 0; n < cg.numScores && *CG_Argv(i); n++) {
        score_t *sp = &cg.scores[n];
        sp->client = atoi(CG_Argv(i++));
        sp->score = atoi(CG_Argv(i++));
        sp->ping = atoi(CG_Argv(i++));
        sp->time = atoi(CG_Argv(i++));

        if (sp->client < 0 || sp->client >= MAX_CLIENTS) {
            sp->client = 0;
        }
        cgs.clientinfo[sp->client].score = sp->score;
        sp->team = cgs.clientinfo[sp->client].team;
    }
    cg.numScores = n;
    CG_SetScoreboardSelection();
}

static void CG_ParseSmScores(void) {
    int i, n;

    cg.numScores = atoi(CG_Argv(1));
    if (cg.numScores > MAX_CLIENTS) {
        cg.numScores = MAX_CLIENTS;
    }
    cg.teamScores[0] = atoi(CG_Argv(2));
    cg.teamScores[1] = atoi(CG_Argv(3));

    i = 4;
    memset(cg.scores, 0, sizeof(cg.scores));
    for (n = 0; n < cg.numScores && *CG_Argv(i); n++) {
        score_t *sp = &cg.scores[n];
        sp->client = atoi(CG_Argv(i++));
        sp->score = atoi(CG_Argv(i++));
        sp->ping = atoi(CG_Argv(i++));
        sp->time = atoi(CG_Argv(i++));
        sp->captures = atoi(CG_Argv(i++));
        sp->alive = atoi(CG_Argv(i++));
        sp->frags = atoi(CG_Argv(i++));
        sp->deaths = atoi(CG_Argv(i++));
        sp->net = sp->frags - sp->deaths;

        if (sp->client < 0 || sp->client >= MAX_CLIENTS) {
            sp->client = 0;
        }
        cgs.clientinfo[sp->client].score = sp->score;
        sp->team = cgs.clientinfo[sp->client].team;
    }
    cg.numScores = n;
    CG_SetScoreboardSelection();
}

int CG_ScoreboardGameType(void) {
#ifdef CGAME_Q3A
    if (cgs.q3aFreeze) {
        return GT_FREEZE;
    }
#endif
    return cgs.gametype;
}

#ifdef CGAME_Q3A
// OSP counts damage events (including each pellet and splash victim), but
// xstats1 reports only total damage. Split the remainder by nominal damage.
static int CG_Q3AGetBestWeapon(const q3aScoreStats_t* stats) {
    int mode = cgs.q3aPhysics.ospMode;
    int team = cgs.gametype == GT_TEAM || cgs.gametype == GT_CA;
    int base[WP_BFG + 1] = {0};
    int fixed = 0, splash = 0, best = WP_NONE, mostKills = WP_NONE, i;
    long long bestDamage = 0;

    if (stats->damageGiven <= 0) return WP_NONE;

    base[WP_GAUNTLET] = 50;
    base[WP_MACHINEGUN] = team ? 5 : 7;
    if (mode & Q3A_OSP_PROMODE) {
        base[WP_MACHINEGUN] = 5;
    } else if (mode & Q3A_OSP_CQ3) {
        base[WP_MACHINEGUN] = team ? 4 : (cgs.gametype == GT_CTF ? 7 : 5);
    }
    base[WP_SHOTGUN] = (mode & (Q3A_OSP_PROMODE | Q3A_OSP_CQ3 | Q3A_OSP_CPMA)) ? 6 : 10;
    base[WP_LIGHTNING] = 8;
    base[WP_RAILGUN] = 100;
    base[WP_GRENADE_LAUNCHER] = base[WP_ROCKET_LAUNCHER] = base[WP_BFG] = 100;
    base[WP_PLASMAGUN] = (mode & Q3A_OSP_PROMODE) ? 15 : 20;

    for (i = WP_GAUNTLET; i <= WP_BFG; i++) {
        base[i] *= stats->weapons[i].hits;
        if (i == WP_GRENADE_LAUNCHER || i == WP_ROCKET_LAUNCHER || i == WP_PLASMAGUN || i == WP_BFG) {
            splash += base[i];
        } else {
            fixed += base[i];
        }
    }

    // Compare scaled integers to retain fractional shares and break ties by lower ID.
    for (i = WP_GAUNTLET; i <= WP_BFG; i++) {
        long long damage = base[i];
        if (splash && stats->damageGiven > fixed) {
            if (i == WP_GRENADE_LAUNCHER || i == WP_ROCKET_LAUNCHER || i == WP_PLASMAGUN || i == WP_BFG) {
                damage *= stats->damageGiven - fixed;
            } else {
                damage *= splash;
            }
        }
        if (damage > bestDamage) {
            bestDamage = damage;
            best = i;
        }
        if (stats->weapons[i].kills > stats->weapons[mostKills].kills) mostKills = i;
    }
    return best != WP_NONE ? best : mostKills;
}

static void CG_Q3AUpdateScoreStats(void) {
    int i, duelCount = 0;

    if (cgs.gametype == GT_DUEL) {
        memset(cg.duelScores, 0, sizeof(cg.duelScores));
        cg.duelScores[0].clientNum = cg.duelScores[1].clientNum = -1;
        cg.duelScoresValid = qfalse;
        cgs.score1stPlayer = cgs.score2ndPlayer = SCORE_NOT_PRESENT;
        cgs.name1stPlayer[0] = cgs.name2ndPlayer[0] = 0;
    }

    for (i = 0; i < cg.numScores; i++) {
        score_t* score = &cg.scores[i];
        const q3aScoreStats_t* stats = &cgs.q3aScoreStats[score->client];

        score->bestWeapon = stats->bestWeapon;
        score->bestWeaponAccuracy = stats->weapons[score->bestWeapon].accuracy;
        score->damageDone = stats->damageGiven;
        score->damageReceived = stats->damageReceived;
        score->frags = stats->kills;
        score->deaths = stats->deaths;

        if (cgs.gametype == GT_DUEL && score->team == TEAM_FREE && duelCount < 2) {
            duelScore_t* duel = &cg.duelScores[duelCount++];

            duel->clientNum = score->client;
            duel->score = score->score;
            duel->ping = score->ping;
            duel->time = score->time;
            duel->accuracy = score->accuracy;
            duel->awardExcellent = score->excellentCount;
            duel->awardImpressive = score->impressiveCount;
            duel->awardHumiliation = score->guantletCount;
            duel->bestWeapon = score->bestWeapon;
            duel->kills = stats->kills;
            duel->deaths = stats->deaths;
            duel->damage = stats->damageGiven;
            duel->redArmorPickups = stats->redArmor;
            duel->yellowArmorPickups = stats->yellowArmor;
            duel->greenArmorPickups = stats->greenArmor;
            duel->megaHealthPickups = stats->megaHealth;
            memcpy(duel->weaponStats, stats->weapons + 1, (ARRAY_LEN(stats->weapons) - 1) * sizeof(duel->weaponStats[0]));
            cg.duelScoresValid = qtrue;
        }
    }

    if (cgs.gametype == GT_DUEL && duelCount > 0) {
        cgs.score1stPlayer = cg.duelScores[0].score;
        cgs.score2ndPlayer = duelCount == 2 ? cg.duelScores[1].score : SCORE_NOT_PRESENT;
        Q_strncpyz(cgs.name1stPlayer, cgs.clientinfo[cg.duelScores[0].clientNum].name, sizeof(cgs.name1stPlayer));
        Q_strncpyz(cgs.name2ndPlayer, duelCount == 2 ? cgs.clientinfo[cg.duelScores[1].clientNum].name : "",
                   sizeof(cgs.name2ndPlayer));
    }
}

static qboolean CG_Q3AStatsNumber(int index, long long min, long long max, long long* value) {
    const char* text = CG_Argv(index);
    char* end;

    *value = strtoll(text, &end, 10);
    return end != text && !*end && *value >= min && *value <= max;
}

// statsinfo and xstats1 share the same packed weapon quads.
static int CG_Q3AWeaponQuads(q3aScoreStats_t* stats, int arg) {
    long long value, hits, attempts;
    int mask, i;

    if (!CG_Q3AStatsNumber(arg++, 0, (1 << (WP_GRAPPLING_HOOK + 1)) - 2, &value) || (value & 1)) {
        return -1;
    }
    mask = (int)value;
    for (i = WP_GAUNTLET; i <= WP_GRAPPLING_HOOK; i++) {
        duelWeaponStats_t* weapon = &stats->weapons[i];

        if (!(mask & (1 << i))) {
            continue;
        }
        // OSP packs pickups and drops in the upper halves of the attempt and hit counts.
        if (!CG_Q3AStatsNumber(arg++, -2147483648LL, 4294967295LL, &hits) ||
            !CG_Q3AStatsNumber(arg++, -2147483648LL, 4294967295LL, &attempts) ||
            !CG_Q3AStatsNumber(arg++, 0, INT_MAX / WP_NUM_WEAPONS, &value)) {
            return -1;
        }
        weapon->hits = (int)(hits & 0xffff);
        weapon->atts = (int)(attempts & 0xffff);
        weapon->drops = (unsigned int)hits >> 16;
        weapon->pickups = (unsigned int)attempts >> 16;
        weapon->kills = (int)value;
        weapon->accuracy = weapon->atts ? 100 * weapon->hits / weapon->atts : 0;
        stats->kills += weapon->kills;

        if (!CG_Q3AStatsNumber(arg++, 0, INT_MAX / WP_NUM_WEAPONS, &value)) {
            return -1;
        }
        weapon->deaths = (int)value;
        stats->deaths += weapon->deaths;
    }
    return arg;
}

static void CG_ParseQ3AStatsInfo(void) {
    q3aScoreStats_t stats = {0};
    long long fields[22];
    int i;

    // Reliable replies are ordered but carry no client number. Discard older
    // outstanding requests after a follow switch or the final request.
    if (!cg.demoPlayback) {
        if (!cg.wstats.pending) {
            return;
        }
        cg.wstats.pending--;
        if (cg.wstats.pending) {
            return;
        }
    }
    if (!strcmp(CG_Argv(1), "0")) {
        cg.wstats.stats.valid = qfalse;
        cg.wstats.unavailable = qtrue;
        return;
    }
    for (i = 1; i <= 21; i++) {
        if (!CG_Q3AStatsNumber(i, INT_MIN, i == 11 || i == 12 ? 4294967295LL : INT_MAX, &fields[i])) {
            return;
        }
    }
    if (CG_Q3AWeaponQuads(&stats, 22) < 0) {
        return;
    }
    stats.kills = (int)fields[4];
    stats.deaths = (int)fields[5];
    stats.damageGiven = (int)fields[9];
    stats.damageReceived = (int)fields[10];
    // OSP packs armor/health above wins/losses. Freeze uses the health bits differently.
    stats.armorTaken = (unsigned int)fields[11] >> 16;
    stats.healthTaken = cgs.q3aFreeze ? 0 : (unsigned int)fields[12] >> 16;
    stats.megaHealth = (int)fields[18];
    stats.greenArmor = (int)fields[19];
    stats.redArmor = (int)fields[20];
    stats.yellowArmor = (int)fields[21];
    stats.valid = qtrue;
    cg.wstats.suicides = (int)fields[6];
    cg.wstats.score = (int)fields[2];
    cg.wstats.wins = (int)fields[11] & 0xffff;
    // OSP reuses losses for thaws and confirmed kills.
    cg.wstats.losses = (int)fields[12] & 0xffff;
    cg.wstats.caps = (int)fields[13];
    cg.wstats.assists = (int)fields[14];
    cg.wstats.defenses = (int)fields[15];
    cg.wstats.returns = (int)fields[16];
    cg.wstats.flagTime = (int)fields[17];
    cg.wstats.killConfirm = atoi(Info_ValueForKey(CG_ConfigString(CS_SERVERINFO), "g_killConfirm")) != 0;
    cg.wstats.stats = stats;
    cg.wstats.unavailable = qfalse;
}

void CG_Q3AUpdateWStats(void) {
    const playerState_t* ps = &cg.snap->ps;
    const qboolean final = cg.intermissionStarted || ps->pm_type == PM_INTERMISSION;
    int target = ps->clientNum;
    qboolean changed;
    int elapsed;

    if (final && cgs.clientinfo[cg.clientNum].team != TEAM_SPECTATOR) {
        target = cg.clientNum;
    }
    if (target < 0 || target >= MAX_CLIENTS) {
        return;
    }
    if (final && !cg.wstats.final) {
        cg.wstats.final = qtrue;
        if (cg_wstatsAuto.integer && cgs.q3aPhysics.osp &&
            !(cgs.gametype == GT_CA && cgs.clientinfo[target].team == TEAM_SPECTATOR)) {
            cg.showWStats = qtrue;
        }
    } else if (final && cg.wstats.finalSent) {
        return;
    }
    if (!cg.showWStats || (!final && ps->pm_type == PM_SPECTATOR && !(ps->pm_flags & PMF_FOLLOW))) {
        cg.wstats.tracking = qfalse;
        return;
    }
    changed = !cg.wstats.tracking || target != cg.wstats.target;
    if (target != cg.wstats.target && !cg.demoPlayback) {
        cg.wstats.stats.valid = qfalse;
        cg.wstats.unavailable = qfalse;
    }
    cg.wstats.target = target;
    if (cg.demoPlayback || !cgs.q3aPhysics.osp) {
        return;
    }
    elapsed = cg.time - cg.wstats.lastSend;
    if (!final && !changed && (elapsed < 1500 || (target == cg.clientNum && ps->pm_type == PM_DEAD))) {
        return;
    }
    if (!final) {
        if (!cg.wstats.refillTime) {
            cg.wstats.tokens = 5;
        } else {
            cg.wstats.tokens += (cg.time - cg.wstats.refillTime) / 300.0f;
        }
        cg.wstats.refillTime = cg.time;
        if (changed && (target != cg.clientNum || !cgs.q3aFrozenClients[cg.clientNum])) {
            cg.wstats.tokens++;
        }
        if (cg.wstats.tokens > 5) {
            cg.wstats.tokens = 5;
        }
        if (cg.wstats.tokens < 1) {
            return;
        }
        cg.wstats.tokens--;
    }
    if (elapsed >= 1500 || elapsed < 0) {
        cg.wstats.pending = 0;
    }
    cg.wstats.finalSent = final;
    cg.wstats.pending++;
    cg.wstats.tracking = qtrue;
    cg.wstats.lastSend = cg.time;
    trap_SendClientCommand("getstatsinfo");
}

static void CG_ParseQ3AXStats(void) {
    q3aScoreStats_t stats = {0};
    int i, client, arg = 1;
    long long value;
    int* totals[] = {&stats.armorTaken, &stats.healthTaken,
                     &stats.damageGiven, &stats.damageReceived, &stats.megaHealth,
                     &stats.greenArmor, &stats.redArmor, &stats.yellowArmor};

    if (!CG_Q3AStatsNumber(arg++, 0, MAX_CLIENTS - 1, &value)) {
        return;
    }
    client = (int)value;
    if (!cgs.clientinfo[client].infoValid) {
        return;
    }
    arg = CG_Q3AWeaponQuads(&stats, arg);
    if (arg < 0) {
        return;
    }
    for (i = 0; i < ARRAY_LEN(totals); i++) {
        // Keep accepting signed armor and health totals from OSP.
        if (!CG_Q3AStatsNumber(arg++, i < 2 ? INT_MIN : 0, INT_MAX, &value)) {
            return;
        }
        *totals[i] = (int)value;
    }

    stats.valid = qtrue;
    stats.bestWeapon = CG_Q3AGetBestWeapon(&stats);
    cgs.q3aScoreStats[client] = stats;
    if (cg.intermissionStarted || (cg.snap && cg.snap->ps.pm_type == PM_INTERMISSION))
        cgs.q3aReport.received |= (uint64_t)1 << client;
    cgs.q3aStatsDeadline = 0;
    cgs.q3aStatsTimeouts = 0;
    CG_Q3AUpdateScoreStats();
}

// Keep the rejection list in an engine cvar so it survives a cgame reload.
static qboolean CG_Q3AStatsRejected(qboolean remember) {
    char address[MAX_OSPATH], token[MAX_OSPATH + 3], list[MAX_STRING_CHARS];

    trap_Cvar_VariableStringBuffer("cl_currentServerAddress", address, sizeof(address));
    if (!address[0] || strchr(address, '|')) {
        return qfalse;
    }
    Com_sprintf(token, sizeof(token), "|%s|", address);
    Q_strlwr(token);
    trap_Cvar_VariableStringBuffer("cg_q3aStatsRejected", list, sizeof(list));
    if (strstr(list, token)) {
        return qtrue;
    }
    if (remember && strlen(list) + strlen(token) < sizeof(list)) {
        Q_strcat(list, sizeof(list), token);
        trap_Cvar_Set("cg_q3aStatsRejected", list);
    }
    return qfalse;
}

static void CG_Q3ACheckStatsRejection(const char* message) {
    char text[MAX_STRING_CHARS];
    char* end;

    if (!cgs.q3aStatsDeadline) {
        return;
    }
    Q_strncpyz(text, message, sizeof(text));
    end = strpbrk(text, "\r\n");
    if (end) {
        *end = '\0';
    }
    Q_CleanStr(text);
    if (!Q_stricmp(text, "Unknown command: statsall") || !Q_stricmp(text, "Unknown command statsall")) {
        cgs.q3aStatsUnavailable = qtrue;
        cgs.q3aStatsDeadline = 0;
        CG_Q3AStatsRejected(qtrue);
    }
}

enum { Q3A_CS_OSP_VERSION = 814 };

static qboolean CG_Q3ARecordEnabled(void) {
    return !cg.demoPlayback && (cg_autoAction.integer & Q3A_AUTO_DEMO) && !cg_q3aAutoRecordDemo.integer;
}

// OSP_SanitizeFilename without the quoting needed by OSP's console commands.
static void CG_Q3AMatchNamePart(const char* src, char* dest, int size) {
    int n = 0;

    while (*src && n < size - 1) {
        unsigned char ch = *src++;
        if (ch == '^' || ch == 27) {
            if ((*src == 'x' || *src == 'X') && strspn(src + 1, "0123456789abcdefABCDEF") >= 6)
                src += 7;
            else if (*src)
                ++src;
            continue;
        }
        if (ch <= ' ' || strchr("\\/:\"*?<>|;", ch) || (ch == '.' && n && dest[n - 1] == '.'))
            continue;
        dest[n++] = ch;
    }
    dest[n] = '\0';
}

static void CG_Q3AMatchName(char* name, int size) {
    char player[MAX_QPATH], map[MAX_QPATH], match[2 * MAX_QPATH + 8];
    qtime_t now;

    CG_Q3AMatchNamePart(cgs.clientinfo[cg.clientNum].name, player, sizeof(player));
    CG_Q3AMatchNamePart(Info_ValueForKey(CG_ConfigString(CS_SERVERINFO), "mapname"), map, sizeof(map));
    if (cgs.gametype == GT_DUEL) {
        char duel[2][MAX_QPATH];
        int i, count = 0;
        for (i = 0; i < cgs.maxclients && count < 2; ++i) {
            const clientInfo_t* ci = &cgs.clientinfo[i];
            if (ci->infoValid && ci->team != TEAM_SPECTATOR) {
                CG_Q3AMatchNamePart(ci->name, duel[count++], sizeof(duel[0]));
            }
        }
        if (count == 2)
            Com_sprintf(match, sizeof(match), "%s-vs-%s", duel[0], duel[1]);
        else
            Com_sprintf(match, sizeof(match), "1v1-unknown-%d", cg.time);
    } else {
        const char* mode = cgs.gametype == GT_TEAM ? "TDM" : cgs.gametype == GT_CTF ? "CTF" :
                           cgs.gametype == GT_CA ? "CA" : "FFA";
        Com_sprintf(match, sizeof(match), "%s-%s", player, mode);
    }
    trap_RealTime(&now);
    Com_sprintf(name, size, "%.*s-%s%s-%04d.%02d.%02d-%02d.%02d.%02d",
                size - 25 - (int)strlen(map) - (cgs.gametype == GT_DUEL ? (int)strlen(player) + 3 : 0),
                match, map, cgs.gametype == GT_DUEL ? va("-(%s)", player) : "",
                now.tm_year + 1900, now.tm_mon + 1, now.tm_mday, now.tm_hour, now.tm_min, now.tm_sec);
}

// OSP brackets the final print messages with clear and currenttime/condump.
// Keep the report separate from the player's console and chat history.
static void CG_Q3AReportCommand(const char* args) {
    static const char prefix[] = "currenttime; condump stats/";
    static const char pattern[] = "0000.00.00/000000.txt";
    const char* stamp;
    int i;

    if (!(cg_autoAction.integer & Q3A_AUTO_STATS) || cgs.q3aReport.saved)
        return;
    if (!strcmp(args, "clear;") || !strcmp(args, "clear")) {
        cgs.q3aReport.collecting = qtrue;
        cgs.q3aReport.length = 0;
        cgs.q3aReport.text[0] = '\0';
        return;
    }
    if (strncmp(args, prefix, sizeof(prefix) - 1))
        return;
    stamp = args + sizeof(prefix) - 1;
    if (strlen(stamp) != sizeof(pattern) - 1)
        return;
    for (i = 0; pattern[i]; ++i) {
        if (pattern[i] == '0' ? (stamp[i] < '0' || stamp[i] > '9') : stamp[i] != pattern[i])
            return;
    }
    Q_strncpyz(cgs.q3aReport.stamp, stamp, sizeof(cgs.q3aReport.stamp));
    cgs.q3aReport.collecting = qfalse;
}

static int CG_Q3AReportText(char* out, int size, const char* text) {
    int length = 0;

    while (*text && length < size - 1) {
        int color = Q_OSPColorToken(text, NULL);
        if (color) {
            text += color;
            continue;
        }
        if (*text == '\n' || *text == '\t' || (byte)*text >= ' ')
            out[length++] = *text;
        ++text;
    }
    out[length] = '\0';
    return length;
}

static void CG_Q3AWriteStats(fileHandle_t file, const char* text) {
    if (file)
        trap_FS_Write(text, (int)strlen(text), file);
    else
        CG_Printf("%s", text);
}

// OSP can send xstats1 instead of printing the weapon table.
static void CG_Q3AWriteWeapons(fileHandle_t file, int client) {
    static const char* weapons[] = {"", "Gauntlet", "MachineGun", "Shotgun", "G.Launcher",
                                    "R.Launcher", "LightningGun", "Railgun", "Plasmagun", "BFG"};
    const q3aScoreStats_t* stats;
    int i, rows = 0;
    char name[MAX_QPATH];

    if (client < 0 || client >= MAX_CLIENTS)
        return;
    stats = &cgs.q3aScoreStats[client];
    if (!stats->valid && cg.wstats.target == client)
        stats = &cg.wstats.stats;
    if (!stats->valid)
        return;
    CG_Q3AReportText(name, sizeof(name), cgs.clientinfo[client].name);
    CG_Q3AWriteStats(file, va("Accuracy info for: %s\n\n", name));
    CG_Q3AWriteStats(file, "Weapon        Accrcy Hits/Atts Kills Deaths Pickup Drops\n"
                            "--------------------------------------------------------\n");
    for (i = WP_GAUNTLET; i <= WP_BFG; ++i) {
        const duelWeaponStats_t* w = &stats->weapons[i];
        if (!w->atts && !w->hits && !w->kills && !w->deaths && !w->pickups && !w->drops)
            continue;
        CG_Q3AWriteStats(file, va("%-12s: %6.1f %4d/%-4d %5d %6d", weapons[i],
                                  w->atts ? 100.0 * w->hits / w->atts : 0.0, w->hits, w->atts, w->kills, w->deaths));
        if (i > WP_MACHINEGUN)
            CG_Q3AWriteStats(file, va(" %6d %5d", w->pickups, w->drops));
        CG_Q3AWriteStats(file, "\n");
        ++rows;
    }
    if (!rows)
        CG_Q3AWriteStats(file, "No weapon info available.\n");
    CG_Q3AWriteStats(file, va("\nDamage Given: %-6d Armor Taken : %d (%d GA, %d YA, %d RA)\n"
                              "Damage Recvd: %-6d Health Taken: %d (%d MH)\n\n",
                              stats->damageGiven, stats->armorTaken, stats->greenArmor, stats->yellowArmor,
                              stats->redArmor, stats->damageReceived, stats->healthTaken, stats->megaHealth));
}

// Intermission can return a spectator's view to their own client slot.
static int CG_Q3AReportTarget(void) {
    int target = cg.snap->ps.clientNum;
    if (cgs.clientinfo[cg.clientNum].team != TEAM_SPECTATOR)
        return cg.clientNum;
    if ((unsigned)target < MAX_CLIENTS && target != cg.clientNum)
        return target;
    return cgs.q3aReportTarget;
}

static void CG_Q3AReportWeapons(fileHandle_t file) {
    const int target = CG_Q3AReportTarget();
    const clientInfo_t* me = &cgs.clientinfo[cg.clientNum];
    const int action = cg_autoAction.integer;
    int i, team = me->team;

    if (team == TEAM_SPECTATOR) {
        if (me->q3aSpectatorTeam == TEAM_RED || me->q3aSpectatorTeam == TEAM_BLUE)
            team = me->q3aSpectatorTeam;
        else if ((unsigned)target < MAX_CLIENTS && cgs.clientinfo[target].infoValid)
            team = cgs.clientinfo[target].team;
    }

    for (i = 0; i < cgs.maxclients; ++i) {
        const clientInfo_t* ci = &cgs.clientinfo[i];
        const uint64_t bit = (uint64_t)1 << i;

        if (!ci->infoValid || ci->team == TEAM_SPECTATOR)
            continue;
        if (cgs.gametype == GT_DUEL) {
            if (ci->team != TEAM_FREE)
                continue;
        } else if (!(action & Q3A_AUTO_ALL_STATS)) {
            if (action & Q3A_AUTO_TEAM_STATS) {
                // In FFA all players share TEAM_FREE.
                if (team == TEAM_SPECTATOR || ci->team != team)
                    continue;
            } else if (i != target) {
                continue;
            }
        }

        // The scoreboard and OSP's end-of-match action can both send xstats1.
        if (!file && (!(cgs.q3aReport.received & bit) || (cgs.q3aReport.processed & bit)))
            continue;
        CG_Q3AWriteWeapons(file, i);
    }
    if (!file)
        cgs.q3aReport.processed = cgs.q3aReport.received;
}

static void CG_Q3ASaveReport(void) {
    static const char* months[] = {"Jan", "Feb", "Mar", "Apr", "May", "Jun",
                                   "Jul", "Aug", "Sep", "Oct", "Nov", "Dec"};
    char path[MAX_QPATH], name[MAX_QPATH];
    fileHandle_t file;
    qtime_t now;
    int i;

    cgs.q3aReport.saved = qtrue;
    cgs.q3aReport.collecting = qfalse;
    trap_RealTime(&now);
    if (!cgs.q3aReport.stamp[0])
        Com_sprintf(cgs.q3aReport.stamp, sizeof(cgs.q3aReport.stamp), "%04d.%02d.%02d/%02d%02d%02d",
                    now.tm_year + 1900, now.tm_mon + 1, now.tm_mday, now.tm_hour, now.tm_min, now.tm_sec);
    Com_sprintf(path, sizeof(path), "stats/%s.txt", cgs.q3aReport.stamp);
    for (i = 1; trap_FS_FOpenFile(path, NULL, FS_READ) > 0; ++i) {
        if (i > 999)
            return;
        Com_sprintf(path, sizeof(path), "stats/%s-%03d.txt", cgs.q3aReport.stamp, i);
    }
    trap_FS_FOpenFile(path, &file, FS_WRITE);
    if (!file) {
        CG_Printf("Could not save %s\n", path);
        return;
    }

    if (!strstr(cgs.q3aReport.text, "Accuracy info for"))
        CG_Q3AReportWeapons(file);
    if (cgs.q3aReport.length) {
        CG_Q3AWriteStats(file, cgs.q3aReport.text);
    } else {
        CG_Q3AWriteStats(file, va("Map: %s\n", Info_ValueForKey(CG_ConfigString(CS_SERVERINFO), "mapname")));
        if (cgs.gametype >= GT_TEAM)
            CG_Q3AWriteStats(file, va("Red: %d  Blue: %d\n", cgs.scores1, cgs.scores2));
        CG_Q3AWriteStats(file, "Team  Player           Score Ping Time Acc\n");
        for (i = 0; i < cg.numScores; ++i) {
            const score_t* row = &cg.scores[i];
            if (row->team == TEAM_SPECTATOR)
                continue;
            CG_Q3AReportText(name, sizeof(name), cgs.clientinfo[row->client].name);
            CG_Q3AWriteStats(file, va("%-5s %-16s %5d %4d %4d %3d\n",
                                      row->team == TEAM_RED ? "Red" : row->team == TEAM_BLUE ? "Blue" : "",
                                      name, row->score, row->ping, row->time, row->accuracy));
        }
    }
    CG_Q3AWriteStats(file, va("\nCurrent time: %02d:%02d:%02d (%02d %s %d)\n\n", now.tm_hour, now.tm_min,
                              now.tm_sec, now.tm_mday, months[now.tm_mon], now.tm_year + 1900));
    trap_FS_FCloseFile(file);
    CG_Printf("Stats saved to %s\n", path);
}

// Accept only known OSP wrappers. Never execute stuff.
static void CG_Q3AAutoActionStuff(void) {
    static const char record[] = "set g_synchronousclients 1;record ' ";
    static const char jpeg[] = "screenshotJPEG ' ";
    static const char screenshot[] = "screenshot ' ";
    char args[MAX_STRING_CHARS];
    char *start, *end, *name;
    const char* suffix;
    int size;

    if (cg.demoPlayback || !cgs.q3aOspSent[0])
        return;
    trap_Args(args, sizeof(args));
    if (!strncmp(args, "clear", 5) || !strncmp(args, "currenttime", 11)) {
        CG_Q3AReportCommand(args);
        return;
    }
    if (!strcmp(args, "stoprecord")) {
        cgs.q3aDemoName[0] = '\0';
        if (CG_Q3ARecordEnabled())
            trap_Q3AAutoRecord("");
        return;
    }
    if (!strncmp(args, record, sizeof(record) - 1)) {
        if (!CG_Q3ARecordEnabled() || cgs.q3aDemoAttempted)
            return;
        start = args + sizeof(record) - 1;
        suffix = "' ;set g_synchronousclients 0;";
        name = cgs.q3aDemoName;
        size = sizeof(cgs.q3aDemoName);
    } else {
        if (!(cg_autoAction.integer & Q3A_AUTO_SCREENSHOT) || cgs.q3aScreenshotTaken)
            return;
        if (!strncmp(args, jpeg, sizeof(jpeg) - 1))
            start = args + sizeof(jpeg) - 1;
        else if (!strncmp(args, screenshot, sizeof(screenshot) - 1))
            start = args + sizeof(screenshot) - 1;
        else
            return;
        suffix = "';";
        name = cgs.q3aScreenshotName;
        size = sizeof(cgs.q3aScreenshotName);
    }
    end = strstr(start, suffix);
    if (!end || end[strlen(suffix)])
        return;
    *end = '\0';
    // OSP doubles apostrophes inside the quoted name.
    for (end = start; (end = strstr(end, "''")) != NULL; ++end)
        memmove(end, end + 1, strlen(end));
    CG_Q3AMatchNamePart(start, name, size);
}

static qboolean CG_Q3AFinalRound(void) {
    return (cgs.gametype != GT_CA && !cgs.q3aFreeze) || cgs.roundlimit <= 0 ||
           cgs.scores1 >= cgs.roundlimit || cgs.scores2 >= cgs.roundlimit;
}

// Called after the intermission scoreboard has been painted.
void CG_Q3AAutoScreenshot(void) {
    char name[sizeof(cgs.q3aScreenshotName) + 4];
    int i;

    if (cg.demoPlayback || !cgs.q3aScreenshotTime || cgs.q3aScreenshotTaken || !cg.scoreBoardShowing ||
        !cg.numScores || cg.time < cgs.q3aScreenshotTime)
        return;

    // Give the OSP command carrying the server's team names time to arrive.
    if (!cgs.q3aScreenshotName[0] && cgs.q3aOspSent[0] && cg.time < cgs.q3aScreenshotTime + 300)
        return;
    cgs.q3aScreenshotTaken = qtrue;
    if (!cgs.q3aScreenshotName[0] || !Q_stricmp(cgs.q3aScreenshotName, "levelshot") ||
        !Q_stricmp(cgs.q3aScreenshotName, "silent"))
        CG_Q3AMatchName(cgs.q3aScreenshotName, sizeof(cgs.q3aScreenshotName));

    Q_strncpyz(name, cgs.q3aScreenshotName, sizeof(name));
    for (i = 0; i < 1000; ++i) {
        if (i)
            Com_sprintf(name, sizeof(name), "%s-%03d", cgs.q3aScreenshotName, i);
        if (trap_FS_FOpenFile(va("screenshots/%s.jpg", name), NULL, FS_READ) <= 0) {
            trap_SendConsoleCommand(va("screenshotncJPEG \"%s\"\n", name));
            CG_QueueSaveNotice("Screenshot Saved\n");
            return;
        }
    }
}

void CG_Q3AAutoActions(void) {
    const char* warmup = CG_ConfigString(CS_WARMUP);
    const int deadline = *warmup == '\\' ? cg.warmup : atoi(warmup);
    const qboolean intermission = cg.intermissionStarted || cg.snap->ps.pm_type == PM_INTERMISSION;
    const qboolean final = deadline >= 0 && cg.snap->ps.pm_type == PM_INTERMISSION && CG_Q3AFinalRound();

    if (cg.demoPlayback)
        return;
    if (!intermission || deadline < 0 || !CG_Q3AFinalRound()) {
        if (!intermission)
            cgs.q3aReportTarget = cg.snap->ps.clientNum;
        if (cgs.q3aReport.fallbackTime || cgs.q3aReport.weaponTime || cgs.q3aReport.received ||
            cgs.q3aReport.collecting || cgs.q3aReport.stamp[0])
            memset(&cgs.q3aReport, 0, sizeof(cgs.q3aReport));
        cgs.q3aScreenshotTime = 0;
        cgs.q3aScreenshotTaken = qfalse;
        cgs.q3aScreenshotName[0] = '\0';
    } else if (!(cg_autoAction.integer & Q3A_AUTO_SCREENSHOT)) {
        cgs.q3aScreenshotTime = 0;
    } else if (cg.snap->ps.pm_type == PM_INTERMISSION && !cgs.q3aScreenshotTime) {
        cgs.q3aScreenshotTime = cg.time + 800;
    }

    if (final && (cg_autoAction.integer & (Q3A_AUTO_TEAM_STATS | Q3A_AUTO_ALL_STATS))) {
        if (!cgs.q3aReport.weaponTime)
            cgs.q3aReport.weaponTime = cg.time + 1200;
        if (cg.time >= cgs.q3aReport.weaponTime && cgs.q3aReport.received != cgs.q3aReport.processed)
            CG_Q3AReportWeapons(0);
    }

    if (final && (cg_autoAction.integer & Q3A_AUTO_STATS) && !cgs.q3aReport.saved) {
        // OSP normally finishes its report at 1800 ms. Allow for late replies.
        if (!cgs.q3aReport.fallbackTime)
            cgs.q3aReport.fallbackTime = cg.time + 3000;
        if ((cgs.q3aReport.stamp[0] || cg.time >= cgs.q3aReport.fallbackTime) &&
            (cgs.q3aReport.length || cg.numScores > 0))
            CG_Q3ASaveReport();
    }

    if (!CG_Q3ARecordEnabled() || deadline < 0) {
        if (cgs.q3aDemoAttempted)
            trap_Q3AAutoRecord("");
        cgs.q3aDemoAttempted = qfalse;
        cgs.q3aDemoEndTime = 0;
        // OSP sends record before updating CS_WARMUP, possibly in a separate snapshot.
        if (!CG_Q3ARecordEnabled())
            cgs.q3aDemoName[0] = '\0';
        return;
    }
    if (intermission) {
        // OSP sets CS_INTERMISSION before PM_INTERMISSION starts the six-second timer.
        if (!final)
            return;
        if (!cgs.q3aDemoEndTime)
            cgs.q3aDemoEndTime = cg.time + 6000;
        if (cgs.q3aDemoAttempted && cg.time >= cgs.q3aDemoEndTime) {
            trap_Q3AAutoRecord("");
            cgs.q3aDemoAttempted = qfalse;
        }
        return;
    }
    if (cgs.q3aDemoEndTime) {
        if (cgs.q3aDemoAttempted)
            trap_Q3AAutoRecord("");
        cgs.q3aDemoEndTime = 0;
        cgs.q3aDemoAttempted = qfalse;
    }
    if (cgs.q3aDemoAttempted)
        return;
    if (!cgs.q3aDemoName[0]) {
        // Only OSP's record command signals ready-up. A positive warmup
        // deadline can also mean a long warmup, a timeout or another round.
        if (cgs.q3aOspUserInfo || cgs.q3aOspSent[0])
            return;
        CG_Q3AMatchName(cgs.q3aDemoName, sizeof(cgs.q3aDemoName));
    }
    // One attempt per match, even if the player stops the demo manually.
    cgs.q3aDemoAttempted = qtrue;
    trap_Q3AAutoRecord(cgs.q3aDemoName);
    cgs.q3aDemoName[0] = '\0';
}

static qboolean CG_Q3ASupportsOSPUserInfo(const char* info) {
    const char* version = Info_ValueForKey(info, "gameversion");

    // osp_gamename 0 advertises baseq3 while keeping the OSP version.
    return !Q_stristr(version, "OSP Tourney") &&
           (!Q_stricmpn(version, "OSP v1", 6) || !Q_stricmp(Info_ValueForKey(info, "gamename"), "osp"));
}

void CG_Q3AUpdateOSPUserInfo(void) {
    char args[64];
    int flags, maxPackets;

    const int action = (cg_autoAction.integer & (Q3A_AUTO_STATS | Q3A_AUTO_SCREENSHOT |
                                                Q3A_AUTO_TEAM_STATS | Q3A_AUTO_ALL_STATS)) |
                       (CG_Q3ARecordEnabled() ? Q3A_AUTO_DEMO : 0);
    if (cg.demoPlayback)
        return;
    if (!cgs.q3aOspUserInfo && !cgs.q3aOspSent[0]) {
        const char* version = cgs.gameState.stringData + cgs.gameState.stringOffsets[Q3A_CS_OSP_VERSION];
        if (!action || !Q_stristr(version, "OSP Tourney"))
            return;
    }

    flags = (cg_followPowerup.integer ? 1 : 0) | (cg_followKiller.integer ? 2 : 0);
    maxPackets = cg_q3aMaxPackets.integer > 0 ? cg_q3aMaxPackets.integer : 125;
    // maxpackets, snaps, timeNudge, custom locations, follow flags, autoAction, JPEG
    Com_sprintf(args, sizeof(args), "%d %d %d 0 %d %d 1", maxPackets, Q3A_REQUESTED_SNAPS,
                cg_q3aTimeNudge.integer, flags, action);

    if (cgs.q3aOspSent[0]) {
        if (!strcmp(args, cgs.q3aOspSent)) {
            cgs.q3aOspPending[0] = 0;
            return;
        }
        if (strcmp(args, cgs.q3aOspPending)) {
            Q_strncpyz(cgs.q3aOspPending, args, sizeof(cgs.q3aOspPending));
            cgs.q3aOspUpdateTime = cg.time + 1200;
            return;
        }
        if (cg.time < cgs.q3aOspUpdateTime) {
            return;
        }
    }

    trap_SendClientCommand(va("%s %s\n", cgs.q3aOspSent[0] ? "uinfo" : "uvinfo", args));
    Q_strncpyz(cgs.q3aOspSent, args, sizeof(cgs.q3aOspSent));
    cgs.q3aOspPending[0] = 0;
}

void CG_Q3ARequestScoreStats(void) {
    const qboolean intermission = cg.snap->ps.pm_type == PM_INTERMISSION;
    const qboolean onscreen = cg.showScores || cg.scoreBoardShowing || intermission;

    if (!cgs.q3aPhysics.osp || cg.demoPlayback || cgs.q3aStatsUnavailable) {
        return;
    }
    if (cgs.q3aStatsDeadline && cg.time >= cgs.q3aStatsDeadline) {
        cgs.q3aStatsDeadline = 0;
        // A timeout can be temporary. Only an explicit rejection disables statsall.
        cgs.q3aStatsNextRequest = cg.time + (++cgs.q3aStatsTimeouts >= 2 ? 30000 : 4000);
        cgs.q3aFinalStatsRequested = qfalse;
    }
    // Finish the delayed request even if +scores was released during the 500 ms gap.
    if ((!onscreen && !cgs.q3aStatsPending) || cgs.q3aStatsDeadline ||
        (intermission && cgs.q3aFinalStatsRequested)) {
        return;
    }
    if (intermission && !cgs.q3aFinalScoreRequested) {
        cgs.q3aFinalScoreRequested = qtrue;
        if (cg.time - cg.scoresRequestTime >= 500) {
            cg.scoresRequestTime = cg.time;
            trap_SendClientCommand("score");
        }
    }
    if (!cg.scoresRequestTime || cg.time - cg.scoresRequestTime < 500 ||
        cg.time < cgs.q3aStatsNextRequest) {
        return;
    }
    if (CG_Q3AStatsRejected(qfalse)) {
        cgs.q3aStatsUnavailable = qtrue;
        return;
    }
    cgs.q3aStatsPending = qfalse;
    cgs.q3aStatsDeadline = cg.time + 3000;
    cgs.q3aStatsNextRequest = cg.time + 4000;
    cgs.q3aFinalStatsRequested = intermission;
    trap_SendClientCommand("statsall");
}
#endif

#ifdef CGAME_Q3A
static void CG_Q3ASetScoreTeam(score_t* score) {
    const clientInfo_t* ci = &cgs.clientinfo[score->client];

    score->team = ci->infoValid ? ci->team : TEAM_SPECTATOR;
    if (cgs.gametype == GT_CA) {
        score->alive = CG_Q3ACAAlive(ci);
    }
}
#endif

static void CG_ParseScores(void) {
    int i, idx;
#ifdef CGAME_Q3A
    const int rowSize = 14;
#else
    const int rowSize = 18;
#endif

    cg.numScores = atoi(CG_Argv(1));
    if (cg.numScores > MAX_CLIENTS) {
        cg.numScores = MAX_CLIENTS;
    }
    cg.teamScores[0] = atoi(CG_Argv(2));
    cg.teamScores[1] = atoi(CG_Argv(3));

    memset(cg.scores, 0, sizeof(cg.scores));
    for (i = 0; i < cg.numScores; i++) {
        score_t *sp = &cg.scores[i];
        idx = i * rowSize + 4;
        sp->client = atoi(CG_Argv(idx++));
        sp->score = atoi(CG_Argv(idx++));
        sp->ping = atoi(CG_Argv(idx++));
        sp->time = atoi(CG_Argv(idx++));
#ifdef CGAME_Q3A
        int scoreFlags = atoi(CG_Argv(idx++));
        int powerups = atoi(CG_Argv(idx++));

        if (cgs.q3aFreeze) {
            sp->thaws = scoreFlags;
        } else if (cgs.q3aPhysics.osp && cgs.gametype == GT_TEAM) {
            sp->net = scoreFlags;
        }
#else
        idx += 2;
#endif
        sp->accuracy = atoi(CG_Argv(idx++));
        sp->impressiveCount = atoi(CG_Argv(idx++));
        sp->excellentCount = atoi(CG_Argv(idx++));
        sp->guantletCount = atoi(CG_Argv(idx++));
        sp->defendCount = atoi(CG_Argv(idx++));
        sp->assistCount = atoi(CG_Argv(idx++));
        sp->perfect = atoi(CG_Argv(idx++));
        sp->captures = atoi(CG_Argv(idx++));
#ifndef CGAME_Q3A
        sp->alive = atoi(CG_Argv(idx++));
        sp->frags = atoi(CG_Argv(idx++));
        sp->deaths = atoi(CG_Argv(idx++));
        sp->bestWeapon = atoi(CG_Argv(idx++));
        sp->net = sp->frags - sp->deaths;
#endif

        if (sp->client < 0 || sp->client >= MAX_CLIENTS) {
            sp->client = 0;
        }
        cgs.clientinfo[sp->client].score = sp->score;
#ifdef CGAME_Q3A
        cgs.clientinfo[sp->client].q3aPowerups = powerups;
#endif
#ifdef CGAME_Q3A
        CG_Q3ASetScoreTeam(sp);
#else
        sp->team = cgs.clientinfo[sp->client].team;
#endif
    }
#ifdef CGAME_Q3A
    CG_Q3AUpdateScoreStats();
#endif
    CG_SetScoreboardSelection();
}

#ifdef CGAME_Q3A
// A CA player can have a spectator session while still belonging to a team.
// st identifies a spectator following a side, even when rt names that side.
int CG_Q3AOverlayTeam(void) {
    const clientInfo_t* me = &cgs.clientinfo[cg.clientNum];
    if (!me->infoValid) return TEAM_FREE;
    if (me->q3aCoach) return me->q3aSpectatorTeam;
    return me->team;
}

static void CG_ParseTeamInfo(void) {
    qboolean seen[MAX_CLIENTS] = {qfalse};
    int i, count, used = 0, team = CG_Q3AOverlayTeam();
    long long value;

    numSortedTeamPlayers = 0;
    if (!CG_Q3AStatsNumber(1, 0, TEAM_MAXOVERLAY, &value)) return;
    count = (int)value;
    if (trap_Argc() != 2 + count * 6) return;

    for (i = 0; i < count; ++i) {
        int client, arg = 2 + i * 6;
        clientInfo_t* ci;
        q3aTeamInfo_t info = {0};
        if (!CG_Q3AStatsNumber(arg++, 0, MAX_CLIENTS - 1, &value)) return;
        client = (int)value;
        if (seen[client]) return;
        seen[client] = qtrue;
        ci = &cgs.clientinfo[client];
        if (!cgs.q3aViewCount) {
            // OSP custom locations append _x_y_z to the location index.
            const char* text = CG_Argv(arg++);
            char* end;
            long location = strtol(text, &end, 10);
            if (end == text || (*end && *end != '_') || location < 0 || location >= MAX_LOCATIONS) return;
            info.location = (int)location;
        }
        if (!CG_Q3AStatsNumber(arg++, 0, INT_MAX, &value)) return;
        info.health = (int)value;
        if (!CG_Q3AStatsNumber(arg++, 0, INT_MAX, &value)) return;
        info.armor = (int)value;
        if (!CG_Q3AStatsNumber(arg++, 0, WP_NUM_WEAPONS - 1, &value)) return;
        info.weapon = (int)value;
        if (!CG_Q3AStatsNumber(arg++, 0, INT_MAX, &value)) return;
        info.powerups = (int)value;
        if (cgs.q3aViewCount) {
            char extra;
            if (sscanf(CG_Argv(arg), "%d_%d_%d%c", &info.ammo, &info.score, &info.ping, &extra) != 3) return;
        }

        if (!ci->infoValid || (team != TEAM_SPECTATOR && ci->team != team)) continue;
        sortedTeamPlayers[used++] = client;
        cgs.q3aTeamInfo[client] = info;
    }
    for (i = 0; i < used; ++i) {
        int client = sortedTeamPlayers[i];
        clientInfo_t* ci = &cgs.clientinfo[client];
        const q3aTeamInfo_t* info = &cgs.q3aTeamInfo[client];
        ci->location = info->location;
        ci->health = info->health;
        ci->armor = info->armor;
        ci->curWeapon = info->weapon;
    }
    cgs.q3aTeamInfoTime = cg.time;
    numSortedTeamPlayers = used;
}
#else
static void CG_ParseTeamInfo(void) {
    int i;
    int client;

    numSortedTeamPlayers = atoi(CG_Argv(1));
    if (numSortedTeamPlayers < 0 || numSortedTeamPlayers > TEAM_MAXOVERLAY) {
        CG_Error("CG_ParseTeamInfo: numSortedTeamPlayers out of range (%d)",
                 numSortedTeamPlayers);
        return;
    }

    for (i = 0; i < numSortedTeamPlayers; i++) {
        client = atoi(CG_Argv(i + 2));
        if (client < 0 || client >= MAX_CLIENTS) {
            CG_Error("CG_ParseTeamInfo: bad client number: %d", client);
            return;
        }
        sortedTeamPlayers[i] = client;
    }
}
#endif

#ifdef CGAME_Q3A
enum {
    Q3A_CS_UNFREEZE_RED_ALIVE = 19,
    Q3A_CS_UNFREEZE_BLUE_ALIVE = 29,
    Q3A_DSTATUS_INTERVAL = 1500,
    Q3A_DSTATUS_TIMEOUT = 4500
};

static const char* CG_Q3ARawConfigString(int index) {
    return cgs.gameState.stringData + cgs.gameState.stringOffsets[index];
}

static void CG_ParseQ3ATeamScores(void) {
    int oldGameType = CG_ScoreboardGameType();
    int redAlive = -1, blueAlive = -1;
    int redScore = atoi(CG_ConfigString(CS_SCORES1));
    int blueScore = atoi(CG_ConfigString(CS_SCORES2));

    cgs.q3aFreeze = cgs.gametype != GT_CA && atoi(CG_Q3ARawConfigString(Q3A_CS_OSP_FREEZE)) != 0;
    if (cgs.q3aFreeze && (redScore != cgs.scores1 || blueScore != cgs.scores2)) {
        cgs.q3aDstatusReceivedTime = 0;
        CG_ClearRoundSpecificTeamTaskMarks();
    }
    if (cgs.q3aFreeze || cgs.gametype == GT_CA) {
        sscanf(CG_ConfigString(CS_SCORES1), "%d %d", &redScore, &redAlive);
        sscanf(CG_ConfigString(CS_SCORES2), "%d %d", &blueScore, &blueAlive);
    }
    if (cgs.q3aFreeze && cgs.q3aPhysics.q3msk &&
        !Q_stricmp(Info_ValueForKey(CG_ConfigString(CS_SERVERINFO), "gamename"), "unfreeze")) {
        sscanf(CG_Q3ARawConfigString(Q3A_CS_UNFREEZE_RED_ALIVE), "%d", &redAlive);
        sscanf(CG_Q3ARawConfigString(Q3A_CS_UNFREEZE_BLUE_ALIVE), "%d", &blueAlive);
    }
    cgs.scores1 = redScore;
    cgs.scores2 = blueScore;
    cgs.teamCountRed = redAlive;
    cgs.teamCountBlue = blueAlive;
    if (cgs.gametype == GT_CA) {
        // OSP restarts tied rounds without awarding a point.
        cgs.roundNum = 1;
        if (redScore >= 0 && blueScore >= 0 && redScore < 32768 && blueScore < 32768) {
            cgs.roundNum += redScore + blueScore;
            if (cgs.roundlimit > 0 && (redScore >= cgs.roundlimit || blueScore >= cgs.roundlimit)) {
                --cgs.roundNum;
            }
        }
    }
    if (oldGameType != CG_ScoreboardGameType()) {
        CG_SetEndScoreboardMenu();
    }
}

static qboolean CG_Q3ACanQueryFreezeStatus(void) {
    return cgs.q3aFreeze && cgs.q3aPhysics.q3msk &&
           cg.snap && !cg.demoPlayback && !cg.warmup && !cg.intermissionStarted &&
           cg.snap->ps.pm_type != PM_INTERMISSION;
}

static qboolean CG_Q3AHasFreezeStatus(void) {
    return CG_Q3ACanQueryFreezeStatus() && cgs.q3aDstatusReceivedTime > 0 &&
           cg.time - cgs.q3aDstatusReceivedTime < Q3A_DSTATUS_TIMEOUT;
}

void CG_Q3ARequestFreezeStatus(void) {
    if (!CG_Q3ACanQueryFreezeStatus()) {
        cgs.q3aDstatusReceivedTime = 0;
        return;
    }
    if (cg.time >= cgs.q3aDstatusNextRequest) {
        cgs.q3aDstatusNextRequest = cg.time + Q3A_DSTATUS_INTERVAL;
        trap_SendClientCommand("getdstatus");
    }
}

static void CG_ParseQ3AFreezeStatus(void) {
    qboolean frozen[MAX_CLIENTS] = {qfalse};
    int i, argc = trap_Argc();

    if (!CG_Q3ACanQueryFreezeStatus()) {
        return;
    }

    // q3msk sends a list of frozen client numbers, or -1 when everyone is alive.
    if (argc != 2 || strcmp(CG_Argv(1), "-1")) {
        for (i = 1; i < argc; ++i) {
            const char* arg = CG_Argv(i);
            char* end;
            long clientNum = strtol(arg, &end, 10);

            if (end == arg || *end || clientNum < 0 || clientNum >= MAX_CLIENTS) {
                return;
            }
            frozen[clientNum] = qtrue;
        }
    }

    memcpy(cgs.q3aFrozenClients, frozen, sizeof(frozen));
    cgs.q3aDstatusReceivedTime = cg.time;
}

// Returns -1 if the player has no usable Freeze Tag status.
int CG_Q3AFreezePlayerAlive(int clientNum) {
    if (!cgs.q3aFreeze || !cg.snap || cg.warmup || cg.intermissionStarted ||
        cg.snap->ps.pm_type == PM_INTERMISSION || clientNum < 0 || clientNum >= MAX_CLIENTS ||
        (cgs.clientinfo[clientNum].team != TEAM_RED && cgs.clientinfo[clientNum].team != TEAM_BLUE)) {
        return -1;
    }
    if (CG_Q3AHasFreezeStatus()) {
        return !cgs.q3aFrozenClients[clientNum];
    }
    // Q3A transmits each playerstate stat as a short.
    if (clientNum >= 16) {
        return -1;
    }
    return !(cg.snap->ps.stats[STAT_CLIENTS_READY] & (1u << clientNum));
}

int CG_Q3AAliveTeamCount(int team) {
    int serverCount, count = 0, i;

    if (team != TEAM_RED && team != TEAM_BLUE) {
        return -1;
    }
    serverCount = team == TEAM_RED ? cgs.teamCountRed : cgs.teamCountBlue;
    if (cgs.gametype == GT_CA && serverCount < 0) {
        for (i = 0; i < MAX_CLIENTS; ++i) {
            const clientInfo_t* ci = &cgs.clientinfo[i];
            if (ci->team == team && CG_Q3ACAAlive(ci)) {
                ++count;
            }
        }
        return count;
    }
    if (!cgs.q3aFreeze || (serverCount >= 0 && !CG_Q3AHasFreezeStatus())) {
        return serverCount;
    }
    for (i = 0; i < MAX_CLIENTS; ++i) {
        int alive;

        if (!cgs.clientinfo[i].infoValid || cgs.clientinfo[i].team != team) {
            continue;
        }
        alive = CG_Q3AFreezePlayerAlive(i);
        if (alive < 0) {
            return serverCount;
        }
        count += alive;
    }
    return count;
}

static void CG_ParseQ3APhysics(void) {
    const char* server = CG_ConfigString(CS_SERVERINFO);
    const char* system = CG_ConfigString(CS_SYSTEMINFO);
    const char* mode = cgs.gameState.stringData + cgs.gameState.stringOffsets[Q3A_CS_OSP_MODE];
    const char* lock = cgs.gameState.stringData + cgs.gameState.stringOffsets[Q3A_CS_MOVEMENT_LOCK];
    q3aPhysics_t physics;

    memset(&physics, 0, sizeof(physics));
    physics.osp = *mode || !Q_stricmp(Info_ValueForKey(server, "gamename"), "osp");
    physics.ospMode = atoi(mode);
    physics.q3msk = BG_Q3AIsQ3MSK(server);
    physics.ratFlags = atoi(Info_ValueForKey(server, "g_altFlags"));
    physics.movementLock = *lock != '\0';
    physics.lockFps = MAX(0, atoi(lock));
    physics.accurate = atoi(Info_ValueForKey(system, "pmove_accurate"));
    if (physics.movementLock) {
        // With CS 912, OSP2-BE interprets a positive override as an FPS target.
        if (physics.accurate > 0) {
            physics.lockFps = physics.accurate;
        }
        physics.accurate = 0;
    } else {
        physics.accurate = MAX(0, MIN(2, physics.accurate));
    }
    physics.floatVelocity = atoi(Info_ValueForKey(system, "pmove_float")) != 0;

    if (memcmp(&physics, &cgs.q3aPhysics, sizeof(physics))) {
        cgs.q3aPhysics = physics;
        trap_Cvar_Set("cl_ospText", physics.osp ? "1" : "0");
        memset(cg.q3mskOverbounceTimes, 0, sizeof(cg.q3mskOverbounceTimes));
        cg.realPredictedValid = qfalse;
    }
}
#endif

void CG_ParseServerinfo(void) {
    const char* info;
    const char* mapname;
    const char* number;
    const char* version;

    info = CG_ConfigString(CS_SERVERINFO);

    cgs.gametype = atoi(Info_ValueForKey(info, "g_gametype"));
#ifdef CGAME_Q3A
    CG_ParseQ3APhysics();
    CG_Q3AParseWeaponPrediction();
    cgs.q3aOspUserInfo = CG_Q3ASupportsOSPUserInfo(info);
    if (!cgs.q3aOspUserInfo) {
        cgs.q3aOspSent[0] = 0;
    }
    if (cgs.gametype == GT_SINGLE_PLAYER) {
        cgs.gametype = GT_FFA;
    }
#endif
    {
        const char* game = Info_ValueForKey(info, "com_gamename");

        cgs.ioqlServer = !Q_stricmp(game, "ioquakelive") || !Q_stricmp(game, "quakezero");
        number = Info_ValueForKey(info, "qz");
        version = Info_ValueForKey(info, "version");
        if (number[0]) {
            cgs.ioqlVersion = BG_IoqlVersion(number);
        } else if (!Q_stricmpn(version, "ioquakelive v", 13)) {
            cgs.ioqlVersion = BG_IoqlVersion(version + 13);
        } else if (!Q_stricmpn(version, "quakezero v", 11)) {
            cgs.ioqlVersion = BG_IoqlVersion(version + 11);
        } else if (!Q_stricmp(game, PRODUCT_NAME)) {
            cgs.ioqlVersion = IOQL_MOVECREDIT_VERSION;
        } else {
            cgs.ioqlVersion = 0;
        }
    }
    trap_Cvar_Set("cg_gametype", va("%i", cgs.gametype));
    cgs.teamsize = atoi(Info_ValueForKey(info, "teamsize"));
    cgs.teamSizeMin = atoi(Info_ValueForKey(info, "g_teamSizeMin"));
    cgs.teamForceBalance = atoi(Info_ValueForKey(info, "g_teamForceBalance"));
    cgs.dmflags = atoi(Info_ValueForKey(info, "dmflags"));
    cgs.fraglimit = atoi(Info_ValueForKey(info, "fraglimit"));
    cgs.capturelimit = atoi(Info_ValueForKey(info, "capturelimit"));
    cgs.scorelimit = atoi(Info_ValueForKey(info, "scorelimit"));
    cgs.mercylimit = atoi(Info_ValueForKey(info, "mercylimit"));
    cgs.timelimit = atoi(Info_ValueForKey(info, "timelimit"));
    cgs.roundlimit = atoi(Info_ValueForKey(info, "roundlimit"));
#ifdef CGAME_Q3A
    if (cgs.gametype == GT_CA && !*Info_ValueForKey(info, "roundlimit")) {
        cgs.roundlimit = cgs.fraglimit; // OSP mirrors roundlimit into serverinfo fraglimit.
    }
#endif
    cgs.roundtimelimit = atoi(Info_ValueForKey(info, "roundtimelimit"));
    cgs.roundWarmupDelay = atoi(Info_ValueForKey(info, "g_roundWarmupDelay"));
    cgs.startingHealth = atoi(Info_ValueForKey(info, "g_startingHealth"));
#ifdef CGAME_Q3A
    if (cgs.startingHealth <= 0) {
        cgs.startingHealth = 100;
    }
#endif
    cgs.adCaptureScoreBonus = atoi(Info_ValueForKey(info, "g_adCaptureScoreBonus"));
    cgs.adElimScoreBonus = atoi(Info_ValueForKey(info, "g_adElimScoreBonus"));
    cgs.adtouchScoreBonus = atoi(Info_ValueForKey(info, "g_adtouchScoreBonus"));
    cgs.freezeRoundDelay = atoi(Info_ValueForKey(info, "g_freezeRoundDelay"));
    cgs.maxclients = atoi(Info_ValueForKey(info, "sv_maxclients"));
    if (cgs.maxclients < 0 || cgs.maxclients > MAX_CLIENTS) {
        cgs.maxclients = MAX_CLIENTS;
    }
    cgs.timeoutCount = atoi(Info_ValueForKey(info, "g_timeoutCount"));
    cgs.timelimit_overtime = atoi(Info_ValueForKey(info, "g_overtime"));
    cgs.itemHeight = atoi(Info_ValueForKey(info, "g_itemHeight"));
    cgs.gravity = atoi(Info_ValueForKey(info, "g_gravity"));
    cgs.weaponRespawn = atoi(Info_ValueForKey(info, "g_weaponRespawn"));
    cgs.itemTimers = atoi(Info_ValueForKey(info, "g_itemTimers"));
    cgs.quadDamageFactor = atoi(Info_ValueForKey(info, "g_quadDamageFactor"));

    trap_Cvar_Set("cg_loadout", Info_ValueForKey(info, "g_loadout"));
    CG_UpdateDisableLoadout(atoi(Info_ValueForKey(info, "g_loadout")));

    mapname = Info_ValueForKey(info, "mapname");
    Com_sprintf(cgs.mapname, sizeof(cgs.mapname), "maps/%s.bsp", mapname);

    cgs.voteFlags = atoi(Info_ValueForKey(info, "g_voteFlags"));
    if (cgs.voteFlags & (VF_MAP | VF_NEXTMAP)) {
        trap_Cvar_Set("ui_mapVotingDisabled", "1");
    } else {
        trap_Cvar_Set("ui_mapVotingDisabled", "0");
    }
    if ((cgs.voteFlags & VF_ENDMAP_VOTING) || cgs.localServer) {
        trap_Cvar_Set("ui_endMapVotingDisabled", "1");
    } else {
        trap_Cvar_Set("ui_endMapVotingDisabled", "0");
    }
    if (cgs.voteFlags & VF_GAMETYPE) {
        trap_Cvar_Set("ui_gameTypeVotingDisabled", "1");
    } else {
        trap_Cvar_Set("ui_gameTypeVotingDisabled", "0");
    }
}

static void CG_ParseWarmup(void) {
    const char* info;
    const char* s;
    int warmup;

    info = CG_ConfigString(CS_WARMUP);

#ifdef CGAME_Q3A
    if (cgs.gametype == GT_CA) {
        // OSP sends an integer deadline, including -1 while waiting for ready.
        warmup = atoi(info);
        cg.warmupRound = 0;
        cg.warmupGametype = -1;
        cg.warmupCount = -1;
        if (cg.snap && warmup > 0 && cg.warmup <= 0) {
            trap_S_StartLocalSound(cgs.media.countPrepareSound, CHAN_ANNOUNCER);
        }
        cg.warmup = warmup;
        trap_Cvar_Set("ui_warmup", va("%i", warmup));
        return;
    }
#endif
    {
        warmup = atoi(Info_ValueForKey(info, "time"));
        s = Info_ValueForKey(info, "g_gametype");
    }
    cg.warmupRound = 0;
    if (*s) {
        cg.warmupGametype = atoi(s);
    } else {
        cg.warmupGametype = -1;
    }

    if (warmup > 0 && cg.warmup < 1) {
        sfxHandle_t sfx = cgs.media.countPrepareTeamSound;

        if (cg.warmupGametype < GT_TEAM &&
            (cgs.gametype < GT_TEAM || cg.warmupGametype == GT_DUEL || cgs.gametype == GT_RR)) {
            sfx = cgs.media.countPrepareSound;
        }
        trap_S_StartLocalSoundVolume(sfx, CHAN_ANNOUNCER, s_announcerVolume.value);
        if (!cg.demoPlayback) {
            trap_MatchAlert(qtrue);
        }
    } else if (warmup < 0 && cg.warmup >= 0) {
        trap_MatchAlert(qfalse);
    }

    cg.warmup = warmup;

    trap_Cvar_Set("ui_warmup", va("%i", warmup));
}

static void CG_ParseWarmupInfo(void) {
    const char* info;
    int warmup;

#ifdef CGAME_Q3A
    if (cgs.gametype == GT_CA) {
        return; // OSP has no separate QL round warmup configstring.
    }
#endif
    info = CG_ConfigString(CS_ROUND_WARMUP);

    warmup = atoi(Info_ValueForKey(info, "time"));
    cg.warmupRound = atoi(Info_ValueForKey(info, "round"));
    cg.timelimitWarnings &= ~8;

    if (cgs.gametype == GT_AD) {
        cg.warmupTurn = atoi(Info_ValueForKey(info, "turn"));
        cg.warmupState = atoi(Info_ValueForKey(info, "state"));
        cg.warmupRound++;
    }

    if (warmup > 0 && cg.warmup < 1 && !cg.demoPlayback && cgs.clientinfo[cg.clientNum].team != TEAM_SPECTATOR) {
        trap_MatchAlert(qtrue);
    }

    cg.warmup = warmup;
}

static void CG_ParseArmorTiered(void) {
    const char* info;

    info = CG_ConfigString(CS_ARMORINFO);
    cgs.armorTiered = atoi(Info_ValueForKey(info, "armor_tiered"));
    trap_Cvar_Set("cg_armorTiered", va("%d", cgs.armorTiered));
}

void CG_ParseConfigParams(void) {
    const char* info;
    const char* val;

    info = CG_ConfigString(CS_PLAYERINFO);

    Q_strncpyz(cgs.playermodelOverride, Info_ValueForKey(info, "g_playermodelOverride"),
               sizeof(cgs.playermodelOverride));
    Q_strncpyz(cgs.playerheadmodelOverride, Info_ValueForKey(info, "g_playerheadmodelOverride"),
               sizeof(cgs.playerheadmodelOverride));
    cgs.allowCustomHeadmodels = atoi(Info_ValueForKey(info, "g_allowCustomHeadmodels"));

    val = Info_ValueForKey(info, "g_playerheadScale");       cgs.playerheadScale = *val ? atof(val) : 1.0f;
    val = Info_ValueForKey(info, "g_playerheadScaleOffset");  cgs.playerheadScaleOffset = *val ? atof(val) : 1.0f;
    val = Info_ValueForKey(info, "g_playerModelScale");       cgs.playerModelScale = *val ? atof(val) : 1.1f;

#ifdef CGAME_Q3A
    cgs.playerModelScale = 1.0f;
#endif
    CG_UpdateAllModelScales();
}

void CG_ParseWeaponInfo(void) {
    static const struct {
        int weapon;
        const char* key;
    } reloads[] = {
        {WP_GAUNTLET, "weapon_reload_gauntlet"},
        {WP_MACHINEGUN, "weapon_reload_mg"},
        {WP_SHOTGUN, "weapon_reload_sg"},
        {WP_GRENADE_LAUNCHER, "weapon_reload_gl"},
        {WP_ROCKET_LAUNCHER, "weapon_reload_rl"},
        {WP_LIGHTNING, "weapon_reload_lg"},
        {WP_RAILGUN, "weapon_reload_rg"},
        {WP_PLASMAGUN, "weapon_reload_pg"},
        {WP_BFG, "weapon_reload_bfg"},
        {WP_GRAPPLING_HOOK, "weapon_reload_hook"},
        {WP_NAILGUN, "weapon_reload_ng"},
        {WP_PROX_LAUNCHER, "weapon_reload_prox"},
        {WP_CHAINGUN, "weapon_reload_cg"},
        {WP_HMG, "weapon_reload_hmg"},
    };
    const char* info = CG_ConfigString(CS_WEAPONINFO);
    const char* val;
    int i;

    for (i = 0; i < ARRAY_LEN(reloads); i++) {
        val = Info_ValueForKey(info, reloads[i].key);
        if (val[0]) {
            bg_weaponReloadTime[reloads[i].weapon] = atoi(val);
        }
    }
}

void CG_ParsePmoveParams(void) {
#ifdef CGAME_Q3A
    const char* info = CG_ConfigString(CS_SYSTEMINFO);
    qboolean useFixed;
    int msec;

    CG_ParseQ3APhysics();
    // OSP CS 809 permits fixed sampling but does not enable it.
    useFixed = atoi(Info_ValueForKey(info, "pmove_fixed")) != 0;
    msec = atoi(Info_ValueForKey(info, "pmove_msec"));

    cgs.q3aSynchronousClients = atoi(Info_ValueForKey(info, "g_synchronousClients")) != 0;
    msec = useFixed ? MAX(8, MIN(33, msec)) : 0;
    if (msec != cgs.q3aPmoveMsec) {
        cgs.q3aPmoveMsec = msec;
        cg.realPredictedValid = qfalse;
        memset(cg.q3mskOverbounceTimes, 0, sizeof(cg.q3mskOverbounceTimes));
    }
#else
    const char *info;
    const char *val;

    info = CG_ConfigString(CS_PMOVEINFO);
    if (!info[0]) {
        return;
    }

    val = Info_ValueForKey(info, "pmove_AirAccel");
    if (*val) PM_SetAirAccel(atof(val));

    val = Info_ValueForKey(info, "pmove_AirStepFriction");
    if (*val) PM_SetAirStepFriction(atof(val));

    val = Info_ValueForKey(info, "pmove_AirSteps");
    if (*val) PM_SetAirSteps(atoi(val));

    val = Info_ValueForKey(info, "pmove_AirStopAccel");
    if (*val) PM_SetAirStopAccel(atof(val));

    val = Info_ValueForKey(info, "pmove_AirControl");
    if (*val) PM_SetAirControl(atof(val));

    val = Info_ValueForKey(info, "pmove_AutoHop");
    if (*val) PM_SetAutoHop(atoi(val));

    val = Info_ValueForKey(info, "pmove_BunnyHop");
    if (*val) PM_SetBunnyHop(atoi(val));

    val = Info_ValueForKey(info, "pmove_ChainJump");
    if (*val) PM_SetChainJump(atoi(val));

    val = Info_ValueForKey(info, "pmove_ChainJumpVelocity");
    if (*val) PM_SetChainJumpVelocity(atof(val));

    val = Info_ValueForKey(info, "pmove_CircleStrafeFriction");
    if (*val) PM_SetCircleStrafeFriction(atof(val));

    val = Info_ValueForKey(info, "pmove_CrouchSlideFriction");
    if (*val) PM_SetCrouchSlideFriction(atof(val));

    val = Info_ValueForKey(info, "pmove_CrouchSlideTime");
    if (*val) PM_SetCrouchSlideTime(atoi(val));

    val = Info_ValueForKey(info, "pmove_CrouchSlide");
    if (*val) PM_SetCrouchSlide(atoi(val));

    val = Info_ValueForKey(info, "pmove_CrouchStepJump");
    if (*val) PM_SetCrouchStepJump(atoi(val));

    val = Info_ValueForKey(info, "pmove_DoubleJump");
    if (*val) PM_SetDoubleJump(atoi(val));

    val = Info_ValueForKey(info, "pmove_JumpTimeDeltaMin");
    if (*val) PM_SetJumpTimeDeltaMin(atof(val));

    val = Info_ValueForKey(info, "pmove_JumpVelocity");
    if (*val) PM_SetJumpVelocity(atof(val));

    val = Info_ValueForKey(info, "pmove_JumpVelocityMax");
    if (*val) PM_SetJumpVelocityMax(atof(val));

    val = Info_ValueForKey(info, "pmove_JumpVelocityScaleAdd");
    if (*val) PM_SetJumpVelocityScaleAdd(atof(val));

    val = Info_ValueForKey(info, "pmove_JumpVelocityTimeThreshold");
    if (*val) PM_SetJumpVelocityTimeThreshold(atof(val));

    val = Info_ValueForKey(info, "pmove_JumpVelocityTimeThresholdOffset");
    if (*val) PM_SetJumpVelocityTimeThresholdOffset(atof(val));

    val = Info_ValueForKey(info, "pmove_noPlayerClip");
    if (*val) PM_SetNoPlayerClip(atoi(val));

    val = Info_ValueForKey(info, "pmove_RampJump");
    if (*val) PM_SetRampJump(atoi(val));

    val = Info_ValueForKey(info, "pmove_RampJumpScale");
    if (*val) PM_SetRampJumpScale(atof(val));

    val = Info_ValueForKey(info, "pmove_StepHeight");
    if (*val) PM_SetStepHeight(atof(val));

    val = Info_ValueForKey(info, "pmove_StepJump");
    if (*val) PM_SetStepJump(atoi(val));

    val = Info_ValueForKey(info, "pmove_StepJumpVelocity");
    if (*val) PM_SetStepJumpVelocity(atof(val));

    val = Info_ValueForKey(info, "pmove_StrafeAccel");
    if (*val) PM_SetStrafeAccel(atof(val));

    val = Info_ValueForKey(info, "pmove_velocity_gh");
    if (*val) PM_SetVelocityGH(atof(val));

    val = Info_ValueForKey(info, "pmove_WalkAccel");
    if (*val) PM_SetWalkAccel(atof(val));

    val = Info_ValueForKey(info, "pmove_WalkFriction");
    if (*val) PM_SetWalkFriction(atof(val));

    val = Info_ValueForKey(info, "pmove_WaterSwimScale");
    if (*val) PM_SetWaterSwimScale(atof(val));

    val = Info_ValueForKey(info, "pmove_WaterWadeScale");
    if (*val) PM_SetWaterWadeScale(atof(val));

    val = Info_ValueForKey(info, "pmove_WeaponRaiseTime");
    if (*val) PM_SetWeaponRaiseTime(atoi(val));

    val = Info_ValueForKey(info, "pmove_WeaponDropTime");
    if (*val) PM_SetWeaponDropTime(atoi(val));

    val = Info_ValueForKey(info, "pmove_WishSpeed");
    if (*val) PM_SetWishSpeed(atof(val));
#endif
}

void CG_SetConfigValues(void) {
    const char* s;

    cgs.scores1 = atoi(CG_ConfigString(CS_SCORES1));
    cgs.scores2 = atoi(CG_ConfigString(CS_SCORES2));
    Q_strncpyz(cgs.firstPlaceName, CG_ConfigString(CS_SCORES1PLAYER), sizeof(cgs.firstPlaceName));
    Q_strncpyz(cgs.secondPlaceName, CG_ConfigString(CS_SCORES2PLAYER), sizeof(cgs.secondPlaceName));
    if (cgs.gametype == GT_DUEL) {
#ifdef CGAME_Q3A
        CG_Q3AUpdateScoreStats();
#else
        cgs.clientNum1stPlayer = atoi(CG_ConfigString(CS_CLIENTNUM1STPLAYER));
        cgs.clientNum2ndPlayer = atoi(CG_ConfigString(CS_CLIENTNUM2NDPLAYER));
        cgs.score1stPlayer = atoi(CG_ConfigString(CS_SCORE1STPLAYER));
        cgs.score2ndPlayer = atoi(CG_ConfigString(CS_SCORE2NDPLAYER));
        Q_strncpyz(cgs.name1stPlayer, CG_ConfigString(CS_NAME1STPLAYER), sizeof(cgs.name1stPlayer));
        Q_strncpyz(cgs.name2ndPlayer, CG_ConfigString(CS_NAME2NDPLAYER), sizeof(cgs.name2ndPlayer));
#endif
    }
    cgs.levelStartTime = atoi(CG_ConfigString(CS_LEVEL_START_TIME));
#ifdef CGAME_Q3A
    cgs.q3aReportTarget = cg.clientNum;
    CG_ParseQ3ATeamScores();
#else
    if (cgs.gametype >= GT_TEAM) {
        cgs.teamCountRed = atoi(CG_ConfigString(CS_TEAMCOUNT_RED));
        cgs.teamCountBlue = atoi(CG_ConfigString(CS_TEAMCOUNT_BLUE));
    }
#endif
    cgs.customSettings = atoi(CG_ConfigString(CS_CUSTOM_SETTINGS));
    cgs.dmgThroughDepth = atof(CG_ConfigString(CS_DMGTHROUGHDEPTH));
    cgs.playerCylinders = atoi(CG_ConfigString(CS_PLAYER_CYLINDERS));
    cgs.freezeEnd = atoi(CG_ConfigString(CS_PAUSE_START_TIME));
    cgs.pauseEnd = atoi(CG_ConfigString(CS_PAUSE_END_TIME));
    cgs.practice = atoi(CG_ConfigString(CS_PRACTICE));
    cgs.freecam = atoi(CG_ConfigString(CS_FREECAM));

    CG_ParsePmoveParams();
    CG_ParseConfigParams();
    CG_ParseWeaponInfo();
    if (cgs.gametype == GT_CTF) {
        s = CG_ConfigString(CS_FLAGSTATUS);
        cgs.redflag = s[0] - '0';
        cgs.blueflag = s[1] - '0';
    } else if (cgs.gametype == GT_1FCTF) {
        s = CG_ConfigString(CS_FLAGSTATUS);
        cgs.flagStatus = s[0] - '0';
    }
    CG_ParseWarmup();
    switch (cgs.gametype) {
    case GT_CA:
    case GT_FREEZE:
    case GT_AD:
    case GT_RR:
        CG_ParseWarmupInfo();
        break;
    default:
        break;
    }
    CG_UpdateDisableLoadout(atoi(Info_ValueForKey(CG_ConfigString(CS_SERVERINFO), "g_loadout")));
}

static void CG_CopyPart(char* out, int size, const char* start, const char* end) {
    int len = (int)(end - start);

    if (len < 0) {
        len = 0;
    }
    if (len >= size) {
        len = size - 1;
    }
    memcpy(out, start, len);
    out[len] = 0;
}

void CG_ShaderStateChanged(void) {
    char originalShader[MAX_QPATH];
    char newShader[MAX_QPATH];
    char timeOffset[16];
    const char* o;
    char *n, *t;

    o = CG_ConfigString(CS_SHADERSTATE);
    while (o && *o) {
        n = strstr(o, "=");
        if (n && *n) {
            CG_CopyPart(originalShader, sizeof(originalShader), o, n);
            n++;
            t = strstr(n, ":");
            if (t && *t) {
                CG_CopyPart(newShader, sizeof(newShader), n, t);
            } else {
                break;
            }
            t++;
            o = strstr(t, "@");
            if (o) {
                CG_CopyPart(timeOffset, sizeof(timeOffset), t, o);
                o++;
                trap_R_RemapShader(originalShader, newShader, timeOffset);
            }
        } else {
            break;
        }
    }
}

static void CG_ConfigStringModified(void) {
    const char* str;
    int num;

    num = atoi(CG_Argv(1));

    trap_GetGameState(&cgs.gameState);

#ifdef CGAME_Q3A
    if (num == Q3A_CS_OSP_FREEZE || num == Q3A_CS_UNFREEZE_RED_ALIVE ||
        num == Q3A_CS_UNFREEZE_BLUE_ALIVE) {
        CG_ParseQ3ATeamScores();
        return;
    }
    if (num == Q3A_CS_PREDICT || num == Q3A_CS_HITBOX) {
        CG_Q3AParseWeaponPrediction();
        return;
    }
    if (num == Q3A_CS_OSP_MODE || num == Q3A_CS_MOVEMENT_LOCK) {
        CG_ParsePmoveParams();
        return;
    }
    num = CG_Q3AConfigIndex(num, qtrue);
    if (num < 0) {
        return;
    }
#else
    CG_ResetPredictionCache();
#endif
    str = CG_ConfigString(num);

    if (num == CS_MUSIC) {
        CG_StartMusic();
    } else if (num == CS_SERVERINFO) {
        CG_ParseServerinfo();
#ifdef CGAME_Q3A
    } else if (num == CS_SYSTEMINFO) {
        CG_ParsePmoveParams();
#endif
    } else if (num == CS_WARMUP) {
#ifdef CGAME_Q3A
        // OSP2-BE resets markers when the server ends the CA warmup.
        if (cgs.gametype == GT_CA && atoi(str) == 0 && cg.warmup) {
            CG_ClearAllTeamTaskMarks();
        }
#endif
        CG_ParseWarmup();
#ifdef CGAME_Q3A
    } else if (num == CS_SCORES1 || num == CS_SCORES2) {
        CG_ParseQ3ATeamScores();
#else
    } else if (num == CS_SCORES1) {
        cgs.scores1 = atoi(str);
    } else if (num == CS_SCORES2) {
        cgs.scores2 = atoi(str);
#endif
    } else if (num == CS_SCORES1PLAYER) {
        Q_strncpyz(cgs.firstPlaceName, str, sizeof(cgs.firstPlaceName));
    } else if (num == CS_SCORES2PLAYER) {
        Q_strncpyz(cgs.secondPlaceName, str, sizeof(cgs.secondPlaceName));
    } else if (num == CS_LEVEL_START_TIME) {
        int levelStartTime = atoi(str);
        if (cgs.gametype == GT_RACE && cg.race.active == 1) {
            cg.race.startTime += levelStartTime - cgs.levelStartTime;
        }
        cgs.levelStartTime = levelStartTime;
    } else if (num == CS_VOTE_TIME) {
        cgs.voteTime = atoi(str);
        cgs.voteModified = qtrue;
        if (cgs.voteTime && !cgs.localServer) {
            trap_Cvar_Set("ui_voteactive", "1");
        } else {
            trap_Cvar_Set("ui_voteactive", "0");
        }
    } else if (num == CS_VOTE_YES) {
        cgs.voteYes = atoi(str);
        cgs.voteModified = qtrue;
    } else if (num == CS_VOTE_NO) {
        cgs.voteNo = atoi(str);
        cgs.voteModified = qtrue;
    } else if (num == CS_VOTE_STRING) {
        Q_strncpyz(cgs.voteString, str, sizeof(cgs.voteString));
        trap_Cvar_Set("ui_votestring", cgs.voteString);
        if (cgs.voteString[0]) {
            CG_AddBufferedSound(cgs.media.voteNow);
        }
    } else if (num == CS_INTERMISSION) {
        cg.intermissionStarted = atoi(str);
        if (cg.intermissionStarted == 1) {
            trap_Cvar_Set("ui_intermission", "1");
        }
    } else if (num >= CS_MODELS && num < CS_MODELS + MAX_MODELS) {
        cgs.gameModels[num - CS_MODELS] = trap_R_RegisterModel(str);
    } else if (num >= CS_SOUNDS && num < CS_SOUNDS + MAX_SOUNDS) {
        if (str[0] != '*') {
            cgs.gameSounds[num - CS_SOUNDS] = trap_S_RegisterSound(str, qfalse);
        }
    } else if (num >= CS_PLAYERS && num < CS_PLAYERS + MAX_CLIENTS) {
        if (num - CS_PLAYERS == cg.clientNum) {
            cg.reloadOtherClients = qtrue;
        }
#ifdef CGAME_Q3A
        if (!str[0]) {
            const uint64_t bit = (uint64_t)1 << (num - CS_PLAYERS);
            cgs.q3aReport.received &= ~bit;
            cgs.q3aReport.processed &= ~bit;
            memset(&cgs.q3aScoreStats[num - CS_PLAYERS], 0, sizeof(cgs.q3aScoreStats[0]));
            CG_Q3AUpdateScoreStats();
        }
#endif
        CG_NewClientInfo(num - CS_PLAYERS);
#ifdef CGAME_Q3A
        // OSP can change team membership between scores replies.
        {
            int row;
            for (row = 0; row < cg.numScores; ++row) {
                if (cg.scores[row].client == num - CS_PLAYERS) {
                    int oldTeam = cg.scores[row].team;
                    CG_Q3ASetScoreTeam(&cg.scores[row]);
                    if (oldTeam != cg.scores[row].team && cg.scoreBoardShowing && cg.snap &&
                        cg.snap->ps.pm_type != PM_INTERMISSION) {
                        CG_SetScoreboardSelection();
                    }
                    break;
                }
            }
        }
#endif
        CG_BuildSpectatorString();
    } else if (num == CS_FLAGSTATUS) {
        if (cgs.gametype == GT_CTF) {
            cgs.redflag = str[0] - '0';
            cgs.blueflag = str[1] - '0';
        } else if (cgs.gametype == GT_1FCTF) {
            cgs.flagStatus = str[0] - '0';
        }
    } else if (num == CS_CLIENTNUM1STPLAYER) {
        cgs.clientNum1stPlayer = atoi(str);
        cg.duelPlayer1 = cgs.clientNum1stPlayer;
    } else if (num == CS_CLIENTNUM2NDPLAYER) {
        cgs.clientNum2ndPlayer = atoi(str);
        cg.duelPlayer2 = cgs.clientNum2ndPlayer;
    } else if (num == CS_SCORE1STPLAYER) {
        cgs.score1stPlayer = atoi(str);
    } else if (num == CS_SCORE2NDPLAYER) {
        cgs.score2ndPlayer = atoi(str);
    } else if (num == CS_NAME1STPLAYER) {
        Q_strncpyz(cgs.name1stPlayer, str, sizeof(cgs.name1stPlayer));
    } else if (num == CS_NAME2NDPLAYER) {
        Q_strncpyz(cgs.name2ndPlayer, str, sizeof(cgs.name2ndPlayer));
    } else if (num == CS_ROUND_START_TIME) {
        cgs.roundStartTime = atoi(str);
        if (cgs.roundStartTime) {
            cgs.roundStarted = qtrue;
        }
    } else if (num == CS_ROUND_WARMUP) {
        CG_ParseWarmupInfo();
    } else if (num == CS_TEAMCOUNT_RED) {
        cgs.teamCountRed = atoi(str);
    } else if (num == CS_TEAMCOUNT_BLUE) {
        cgs.teamCountBlue = atoi(str);
    } else if (num == CS_ARMORINFO) {
        CG_ParseArmorTiered();
    } else if (num == CS_PLAYERINFO) {
        CG_ParseConfigParams();
    } else if (num == CS_ROTATIONMAPS) {
        cg.mapVoteActive = (str[0] != '\0');
    } else if (num == CS_SHADERSTATE) {
        CG_ShaderStateChanged();
    } else if (num == CS_PMOVEINFO) {
        CG_ParsePmoveParams();
    } else if (num == CS_WEAPONINFO) {
        CG_ParseWeaponInfo();
    } else if (num == CS_CUSTOM_SETTINGS) {
        cgs.customSettings = atoi(str);
    } else if (num == CS_DISABLE_VOTE_UI) {
        if (atoi(str)) {
            trap_Cvar_Set("ui_voteactive", "0");
        }
    } else if (num == CS_DMGTHROUGHDEPTH) {
        cgs.dmgThroughDepth = atof(str);
    } else if (num == CS_PLAYER_CYLINDERS) {
        cgs.playerCylinders = atoi(str);
    } else if (num == CS_PAUSE_START_TIME) {
        cgs.freezeEnd = atoi(str);
    } else if (num == CS_PAUSE_END_TIME) {
        cgs.pauseEnd = atoi(str);
    } else if (num == CS_PRACTICE) {
        cgs.practice = atoi(str);
    } else if (num == CS_FREECAM) {
        cgs.freecam = atoi(str);
    } else if (num == CS_ALLREADY_TIME) {
        cgs.allReadyTime = atoi(str);
    } else if (num == CS_DISABLE_LOADOUT || num == CS_STARTING_WEAPONS) {
        CG_UpdateDisableLoadout(atoi(Info_ValueForKey(CG_ConfigString(CS_SERVERINFO), "g_loadout")));
    }
}

static void CG_AddToTeamChat(const char* str) {
    int len = 0;
    char *p, *line, *space = NULL;
    const char* afterSpace = NULL;
    char color[9] = S_COLOR_WHITE;
    char spaceColor[9];
    int chatHeight;

    if (cg_teamChatHeight.integer < TEAMCHAT_HEIGHT) {
        chatHeight = cg_teamChatHeight.integer;
    } else {
        chatHeight = TEAMCHAT_HEIGHT;
    }

    if (chatHeight <= 0 || cg_teamChatTime.integer <= 0) {
        cgs.teamChatPos = cgs.teamLastChatPos = 0;
        return;
    }

    line = p = cgs.teamChatMsgs[cgs.teamChatPos % chatHeight];
    while (*str) {
        int rgb;
        int token = CG_TextColorToken(str, &rgb);
        int bytes = token ? token : 1;

        if (len >= TEAMCHAT_WIDTH || p - line + bytes >= sizeof(cgs.teamChatMsgs[0])) {
            if (space) {
                str = afterSpace;
                p = space;
                Q_strncpyz(color, spaceColor, sizeof(color));
            }
            *p = '\0';
            cgs.teamChatMsgTimes[cgs.teamChatPos % chatHeight] = cg.time;

            cgs.teamChatPos++;
            line = p = cgs.teamChatMsgs[cgs.teamChatPos % chatHeight];
            Q_strncpyz(p, color, sizeof(cgs.teamChatMsgs[0]));
            p += strlen(color);
            len = 0;
            space = NULL;
            continue;
        }

        if (token) {
            memcpy(p, str, token);
#ifdef CGAME_Q3A
            if (!cgs.q3aPhysics.osp || rgb >= 0)
#endif
            {
                memcpy(color, str, token);
                color[token] = '\0';
            }
        } else {
            if (*str == ' ') {
                space = p;
                afterSpace = str + 1;
                Q_strncpyz(spaceColor, color, sizeof(spaceColor));
            }
            *p = *str;
            len++;
        }
        p += bytes;
        str += bytes;
    }
    *p = 0;

    cgs.teamChatMsgTimes[cgs.teamChatPos % chatHeight] = cg.time;
    cgs.teamChatPos++;

    if (cgs.teamChatPos - cgs.teamLastChatPos > chatHeight)
        cgs.teamLastChatPos = cgs.teamChatPos - chatHeight;
}

#define MAX_VOICEFILESIZE 16384
#define MAX_VOICECHATS    64
#define MAX_VOICESOUNDS   64
#define MAX_CHATSIZE      64

typedef struct {
    char        id[64];
    int         numSounds;
    sfxHandle_t sounds[MAX_VOICESOUNDS];
    char        chats[MAX_VOICESOUNDS][MAX_CHATSIZE];
} qlVoiceChat_t;

typedef struct {
    char          name[64];
    int           gender;
    int           numVoiceChats;
    qlVoiceChat_t voiceChats[MAX_VOICECHATS];
} qlVoiceFile_t;

typedef struct {
    char name[64];
    int  index;
} qlVoiceNameCache_t;

static qlVoiceFile_t       voiceFiles[MAX_VOICEFILES];
static qlVoiceNameCache_t  voiceChatLists[MAX_VOICECHATS];
static bufferedVoiceChat_t voiceChatBuffer[MAX_VOICECHATBUFFER];
static qlVoiceFile_t*      cg_currentVoiceChatList;

extern vmCvar_t cg_playVoiceChats;
extern vmCvar_t cg_showVoiceText;

void CG_LoadVoiceChats(void) {
    memset(voiceChatLists, 0, sizeof(voiceChatLists));
    memset(voiceFiles, 0, sizeof(voiceFiles));
    cg_currentVoiceChatList = NULL;
}

int CG_ParseVoiceChats(const char* filename) {
    fileHandle_t f;
    int len;
    char buf[MAX_VOICEFILESIZE];
    char* p;
    const char* token;
    int i;

    len = trap_FS_FOpenFile(filename, &f, FS_READ);
    if (!f) {
        return -1;
    }
    if (len >= (int)sizeof(buf)) {
        CG_Printf("^1voice chat file too large: %s is %i, max allowed is %i\n",
                  filename, len, MAX_VOICEFILESIZE);
        trap_FS_FCloseFile(f);
        return -1;
    }

    trap_FS_Read(buf, len, f);
    buf[len] = '\0';
    trap_FS_FCloseFile(f);

    p = buf;
    token = COM_ParseExt(&p, qtrue);
    if (!token || !token[0]) {
        return -1;
    }

    for (i = 0; i < MAX_VOICEFILES; i++) {
        if (!Q_stricmpn(token, voiceFiles[i].name, sizeof(voiceFiles[i].name))) {
            return i;
        }
    }
    return -1;
}

qboolean CG_GetVoiceChat(const char* cmd, sfxHandle_t* snd, const char** chat) {
    qlVoiceFile_t* list = cg_currentVoiceChatList;
    int i, rnd;

    if (!list) {
        return qfalse;
    }

    for (i = 0; i < list->numVoiceChats; i++) {
        if (cmd == NULL) {
            continue;
        }
        if (!Q_stricmp(cmd, list->voiceChats[i].id)) {
            rnd = (int)(((float)(rand() & 0x7fff) / 32768.0f) * list->voiceChats[i].numSounds);
            *snd = list->voiceChats[i].sounds[rnd];
            *chat = list->voiceChats[i].chats[rnd];
            return qtrue;
        }
    }
    return qfalse;
}

void CG_VoiceChatListForClient(int clientNum) {
    clientInfo_t* ci;
    char vchatName[64];
    char vchatFile[64];
    int pass;
    int i, j;
    int vchatIndex;
    const char* name;
    int searchGender;

    if (clientNum < 0 || clientNum >= MAX_CLIENTS) {
        clientNum = 0;
    }
    ci = &cgs.clientinfo[clientNum];

    for (pass = 0; pass < 2; pass++) {
        if (pass == 0) {
            if (ci->forcedHeadModel[0] == '*') {
                Com_sprintf(vchatName, sizeof(vchatName), "%s/%s",
                            ci->forcedHeadModel + 1, ci->forcedHeadSkin);
            } else {
                Com_sprintf(vchatName, sizeof(vchatName), "%s/%s",
                            ci->forcedHeadModel, ci->forcedHeadSkin);
            }
        } else {
            if (ci->forcedHeadModel[0] == '*') {
                name = ci->forcedHeadModel + 1;
            } else {
                name = ci->forcedHeadModel;
            }
            Com_sprintf(vchatName, sizeof(vchatName), "%s", name);
        }

        for (i = 0; i < MAX_VOICECHATS; i++) {
            if (voiceChatLists[i].name[0] &&
                !Q_stricmp(vchatName, voiceChatLists[i].name)) {
                cg_currentVoiceChatList = &voiceFiles[voiceChatLists[i].index];
                return;
            }
        }

        for (i = 0; i < MAX_VOICECHATS; i++) {
            if (!voiceChatLists[i].name[0]) {
                Com_sprintf(vchatFile, sizeof(vchatFile), "scripts/%s.vc", vchatName);
                vchatIndex = CG_ParseVoiceChats(vchatFile);
                if (vchatIndex != -1) {
                    Q_strncpyz(voiceChatLists[i].name, vchatName,
                               sizeof(voiceChatLists[i].name));
                    voiceChatLists[i].index = vchatIndex;
                    cg_currentVoiceChatList = &voiceFiles[vchatIndex];
                    return;
                }
                break;
            }
        }
    }

    searchGender = ci->gender;
    for (pass = 0; pass < 2; pass++) {
        for (i = 0; i < MAX_VOICEFILES; i++) {
            if (voiceFiles[i].name[0] && voiceFiles[i].gender == searchGender) {
                for (j = 0; j < MAX_VOICECHATS; j++) {
                    if (!voiceChatLists[j].name[0]) {
                        Q_strncpyz(voiceChatLists[j].name, vchatName,
                                   sizeof(voiceChatLists[j].name));
                        voiceChatLists[j].index = i;
                        break;
                    }
                }
                cg_currentVoiceChatList = &voiceFiles[i];
                return;
            }
        }
        if (searchGender == 0) {
            break;
        }
        searchGender = 0;
    }

    for (i = 0; i < MAX_VOICECHATS; i++) {
        if (!voiceChatLists[i].name[0]) {
            Q_strncpyz(voiceChatLists[i].name, vchatName,
                       sizeof(voiceChatLists[i].name));
            voiceChatLists[i].index = 0;
            break;
        }
    }
    cg_currentVoiceChatList = &voiceFiles[0];
}

void CG_PlayVoiceChat(bufferedVoiceChat_t* vchat) {
    int orderTask;

    if (cg.intermissionStarted == 1) {
        return;
    }

    if (cg_playVoiceChats.integer) {
        trap_S_StartLocalSound(vchat->snd, CHAN_VOICE);

        if (vchat->clientNum != cg.snap->ps.clientNum) {
            orderTask = CG_ValidOrder(vchat->cmd);
            if (orderTask > 0) {
                cgs.acceptOrderTime = cg.time + 5000;
                Q_strncpyz(cgs.acceptVoice, vchat->cmd, sizeof(cgs.acceptVoice));
                cgs.acceptTask = orderTask;
                cgs.currentOrder = vchat->clientNum;
            }
            Menus_ActivateByName("voiceMenu");
            cg.voiceTime = cg.time;
        }
    }

    if (vchat->voiceOnly == qfalse && cg_showVoiceText.integer) {
        CG_AddToTeamChat(vchat->message);
        CG_Printf("%s\n", vchat->message);
    }

    voiceChatBuffer[cg.voiceChatBufferOut].snd = 0;
}

void CG_AddBufferedVoiceChat(bufferedVoiceChat_t* vchat) {
    if (cg.intermissionStarted == 1) {
        return;
    }

    memcpy(&voiceChatBuffer[cg.voiceChatBufferIn], vchat, sizeof(bufferedVoiceChat_t));
    cg.voiceChatBufferIn = (cg.voiceChatBufferIn + 1) % MAX_VOICECHATBUFFER;

    if (cg.voiceChatBufferIn == cg.voiceChatBufferOut) {
        CG_PlayVoiceChat(&voiceChatBuffer[cg.voiceChatBufferOut]);
        cg.voiceChatBufferOut = (cg.voiceChatBufferOut + 1) % MAX_VOICECHATBUFFER;
    }
}

void CG_PlayBufferedVoiceChats(void) {
    if (cg.voiceChatTime < cg.time &&
        cg.voiceChatBufferOut != cg.voiceChatBufferIn &&
        voiceChatBuffer[cg.voiceChatBufferOut].snd != 0) {
        CG_PlayVoiceChat(&voiceChatBuffer[cg.voiceChatBufferOut]);
        cg.voiceChatBufferOut = (cg.voiceChatBufferOut + 1) % MAX_VOICECHATBUFFER;
        cg.voiceChatTime = cg.time + 1000;
    }
}

void CG_VoiceChatLocal(int clientNum, const char* cmd) {
    bufferedVoiceChat_t vchat;
    sfxHandle_t snd;
    const char* chatStr;

    if (cg.intermissionStarted == 1) {
        return;
    }

    if (clientNum < 0 || clientNum >= MAX_CLIENTS) {
        clientNum = 0;
    }
    cgs.currentVoiceClient = clientNum;

    CG_VoiceChatListForClient(clientNum);

    if (!CG_GetVoiceChat(cmd, &snd, &chatStr)) {
        return;
    }

    vchat.clientNum = clientNum;
    vchat.snd = snd;
    vchat.voiceOnly = qfalse;
    Q_strncpyz(vchat.cmd, cmd, sizeof(vchat.cmd));
    Com_sprintf(vchat.message, sizeof(vchat.message), "(%s): ^5%s",
                cgs.clientinfo[clientNum].name, chatStr);

    CG_AddBufferedVoiceChat(&vchat);
}

static void CG_MapRestart(void) {
#ifdef CGAME_Q3A
    CG_Q3AResetPrediction();
    CG_Q3AResetWeaponPrediction();
    cgs.q3aOspSent[0] = 0;
    cgs.q3aDstatusReceivedTime = 0;
    cgs.q3aDstatusNextRequest = 0;
    cgs.q3aStatsDeadline = cgs.q3aStatsNextRequest = cgs.q3aStatsTimeouts = 0;
    cgs.q3aStatsPending = qfalse;
    cgs.q3aFinalStatsRequested = cgs.q3aFinalScoreRequested = qfalse;
    memset(&cgs.q3aReport, 0, sizeof(cgs.q3aReport));
    cgs.q3aScreenshotTime = 0;
    cgs.q3aScreenshotTaken = qfalse;
    cgs.q3aScreenshotName[0] = '\0';
    memset(cgs.q3aScoreStats, 0, sizeof(cgs.q3aScoreStats));
    memset(&cg.wstats, 0, sizeof(cg.wstats));
    cg.showWStats = qfalse;
    memset(cg.q3mskOverbounceTimes, 0, sizeof(cg.q3mskOverbounceTimes));
#endif
    if (cg_showmiss.integer) {
        CG_Printf("CG_MapRestart\n");
    }

    CG_InitLocalEntities();
    CG_InitMarkPolys();
    CG_ClearParticles();
    if (CG_RagdollEnabled()) {
        CG_RagdollReset();
    }

    cg.damageTime = 0;
    cg.intermissionStarted = qfalse;
    cg.fraglimitWarnings = 0;
    cg.timelimitWarnings = 0;
    cg.mapRestart = qtrue;
#ifdef CGAME_Q3A
    cg.validPPS = qfalse;
    cg.realPredictedValid = qfalse;
    VectorClear(cg.predictedError);
    cg.predictedErrorTime = 0;
    cg.stepTime = 0;
    cg.stepChange = 0;
    cg.numScores = 0;
    numSortedTeamPlayers = 0;
#ifdef CGAME_Q3A
    cgs.q3aViewCount = 0;
#endif
    CG_SetConfigValues();
    CG_ShaderStateChanged();
#endif
    cg.soundBufferLocked = qfalse;
    cg.itemPickup = 0;
    cg.itemPickupTime = 0;
    cg.itemPickupLast = 0;
    cg.itemPickupBlendTime = 0;
    cg.itemPickupCount = 1;
    cg.levelShot = qfalse;
    cgs.voteTime = 0;
    cg.complaintClient = -1;
    cg.complaintEndTime = 0;
    cgs.allReadyTime = 0;

    CG_ResetAnnouncements();
    CG_StartMusic();
    trap_S_ClearLoopingSounds(qtrue);
    memset(cg.obituaries, 0, sizeof(cg.obituaries));
    memset(&cg.race, 0, sizeof(cg.race));
    cg.obitSlideStart = 0;
    cg.obitSlideKey = 0;

#ifdef CGAME_Q3A
    if (cgs.gametype == GT_CA) {
        if (cg.warmup == 0) {
            trap_S_StartLocalSound(cgs.media.countFightSound, CHAN_ANNOUNCER);
            CG_CenterPrint("FIGHT!", 101, 0.5f);
        }
    } else
#endif
    if (!cg.warmup && !BG_IsRoundBasedGameType(cgs.gametype)) {
        CG_PlayFightSound();
    }
    trap_Cvar_Set("cg_thirdPerson", "0");
    trap_Cvar_Set("ui_voteactive", "0");
    CG_ResetSpecItemTimers();
}

#define CHAT_REPEAT_TIME 10000

static qboolean CG_ChatRepeated(int sender, const char* arg) {
    static struct {
        char text[MAX_STRING_CHARS];
        int time;
        int copies;
    } last[MAX_CLIENTS];

    if (cg_chatMaxRepeats.integer <= 0 || sender < 0 || sender >= MAX_CLIENTS) {
        return qfalse;
    }
    if (cg.time < last[sender].time || cg.time - last[sender].time > CHAT_REPEAT_TIME ||
        strcmp(last[sender].text, arg)) {
        Q_strncpyz(last[sender].text, arg, sizeof(last[sender].text));
        last[sender].copies = 0;
    }
    last[sender].time = cg.time;
    return ++last[sender].copies > cg_chatMaxRepeats.integer;
}

#ifndef CGAME_Q3A
static void CG_ChatConsoleAvatar(int sender) {
    const clientInfo_t* ci;

    if (!cg_drawProfileImages.integer || sender < 0 || sender >= MAX_CLIENTS || !cgs.clientinfo[sender].infoValid) {
        return;
    }
    ci = &cgs.clientinfo[sender];
    trap_ConsoleAvatar(ci->steamId,
                       va("models/players/%s/icon_%s.tga", ci->headModelName, ci->headSkinName));
}

#endif

static void CG_RemoveChatEscapeChar(char* text) {
    int i, l;

    l = 0;
    for (i = 0; text[i]; i++) {
        if (text[i] == '\x19')
            continue;
        text[l++] = text[i];
    }
    text[l] = '\0';
}

void CG_ParseAccuracy(void) {
    int i;
    for (i = 0; i < MAX_WEAPONS && i < trap_Argc() - 1; i++) {
        cg.accuracyStats.accuracy[i] = atoi(CG_Argv(i + 1));
    }
    cg.accuracyStats.time = cg.time;
    cg.accuracyStats.clientNum = cg.snap ? cg.snap->ps.clientNum : 0;
    cg.accuracyStats.valid = qtrue;
}

static void CG_DuelScoreToScore(score_t *sp, const duelScore_t *ds) {
    sp->client = ds->clientNum;
    if (sp->client < 0 || sp->client >= MAX_CLIENTS) {
        sp->client = 0;
    }
    sp->score = ds->score;
    sp->ping = ds->ping;
    sp->time = ds->time;
    sp->frags = ds->kills;
    sp->deaths = ds->deaths;
    sp->accuracy = ds->accuracy;
    sp->bestWeapon = ds->bestWeapon;
    sp->damageDone = ds->damage;
    sp->perfect = ds->perfect;
    sp->impressiveCount = ds->awardImpressive;
    sp->excellentCount = ds->awardExcellent;
    sp->guantletCount = ds->awardHumiliation;
    sp->net = ds->kills - ds->deaths;
    sp->team = cgs.clientinfo[sp->client].team;
}

void CG_ParseDuelScores(void) {
    int j, idx;
    int player;
    int slot;

    cg.numScores = atoi(CG_Argv(1));
    if (cg.numScores > MAX_CLIENTS) {
        cg.numScores = MAX_CLIENTS;
    }

    memset(cg.scores, 0, sizeof(cg.scores));

    if (cg.warmup) {
        memset(cg.duelScores, 0, sizeof(cg.duelScores));
        cg.duelScores[0].clientNum = -1;
        cg.duelScores[1].clientNum = -1;
    }

    idx = 2;
    slot = 0;
    for (player = 0; player < cg.numScores; player++) {
        duelScore_t *ds;

        if (cg.intermissionStarted == 1 && cg.numScores < 2 &&
            atoi(CG_Argv(2)) != cg.duelScores[0].clientNum) {
            if (slot < MAX_CLIENTS) {
                CG_DuelScoreToScore(&cg.scores[slot], &cg.duelScores[0]);
            }
            slot++;
        }

        ds = &cg.duelScores[slot < 2 ? slot : 1];
        ds->clientNum = atoi(CG_Argv(idx++));
        ds->score = atoi(CG_Argv(idx++));
        ds->ping = atoi(CG_Argv(idx++));
        ds->time = atoi(CG_Argv(idx++));
        ds->kills = atoi(CG_Argv(idx++));
        ds->deaths = atoi(CG_Argv(idx++));
        ds->accuracy = atoi(CG_Argv(idx++));
        ds->bestWeapon = atoi(CG_Argv(idx++));
        ds->damage = atoi(CG_Argv(idx++));
        ds->awardImpressive = atoi(CG_Argv(idx++));
        ds->awardExcellent = atoi(CG_Argv(idx++));
        ds->awardHumiliation = atoi(CG_Argv(idx++));
        ds->perfect = atoi(CG_Argv(idx++));
        ds->redArmorPickups = atoi(CG_Argv(idx++));
        ds->redArmorTime = atof(CG_Argv(idx++));
        ds->yellowArmorPickups = atoi(CG_Argv(idx++));
        ds->yellowArmorTime = atof(CG_Argv(idx++));
        ds->greenArmorPickups = atoi(CG_Argv(idx++));
        ds->greenArmorTime = atof(CG_Argv(idx++));
        ds->megaHealthPickups = atoi(CG_Argv(idx++));
        ds->megaHealthTime = atof(CG_Argv(idx++));
        for (j = 0; j < 14; j++) {
            if (idx >= trap_Argc()) break;
            ds->weaponStats[j].hits = atoi(CG_Argv(idx++));
            ds->weaponStats[j].atts = atoi(CG_Argv(idx++));
            ds->weaponStats[j].accuracy = atoi(CG_Argv(idx++));
            ds->weaponStats[j].damage = atoi(CG_Argv(idx++));
            ds->weaponStats[j].kills = atoi(CG_Argv(idx++));
        }

        if (slot < MAX_CLIENTS) {
            CG_DuelScoreToScore(&cg.scores[slot], ds);
        }
        slot++;
    }

    cg.duelScoresValid = qtrue;
    CG_SetScoreboardSelection();
}

void CG_InitScores(void) {
    int i;

    memset(cg.adScores, 0, sizeof(cg.adScores));
    cg.teamScores[0] = 0;
    cg.teamScores[1] = 0;

    for (i = 0; i < 20; i++) {
        cg.adScores[i] = atoi(CG_Argv(i + 1));
    }
    cg.teamScores[0] = atoi(CG_Argv(21));
    cg.teamScores[1] = atoi(CG_Argv(22));
}

static void CG_DamageText(char* out, int size, const char* label, int damage, int hits) {
    if (damage) {
        Com_sprintf(out, size, "%s %i in %i %s", label, damage, hits, hits == 1 ? "hit" : "hits");
    } else {
        Com_sprintf(out, size, "%s 0", label);
    }
}

static char damageLines[MAX_CLIENTS + 1][256];
static int damageLineCount;

void CG_FlushDamageReport(void) {
    int i;

    for (i = 0; i < damageLineCount; i++) {
        CG_Printf("[skipnotify]%s\n", damageLines[i]);
    }
    damageLineCount = 0;
}

static void CG_ParseDamageReport(void) {
    static char cols[MAX_CLIENTS][4][96];
    struct {
        int client, given, givenHits, taken, takenHits, health, armor;
    } rows[MAX_CLIENTS], swap;
    int width[4] = {0, 0, 0, 0};
    int i, j, k, count = 0, args = trap_Argc();

    if (!cg_damageReport.integer) {
        return;
    }
    for (i = 3; i + 6 < args && count < MAX_CLIENTS; i += 7) {
        rows[count].client = atoi(CG_Argv(i));
        rows[count].given = atoi(CG_Argv(i + 1));
        rows[count].givenHits = atoi(CG_Argv(i + 2));
        rows[count].taken = atoi(CG_Argv(i + 3));
        rows[count].takenHits = atoi(CG_Argv(i + 4));
        rows[count].health = atoi(CG_Argv(i + 5));
        rows[count].armor = atoi(CG_Argv(i + 6));
        if (rows[count].client >= 0 && rows[count].client < MAX_CLIENTS && cgs.clientinfo[rows[count].client].infoValid) {
            count++;
        }
    }
    if (!count) {
        return;
    }
    for (i = 1; i < count; i++) {
        for (j = i; j > 0 && (rows[j].given > rows[j - 1].given ||
                              (rows[j].given == rows[j - 1].given && rows[j].taken > rows[j - 1].taken)); j--) {
            swap = rows[j];
            rows[j] = rows[j - 1];
            rows[j - 1] = swap;
        }
    }
    for (i = 0; i < count; i++) {
        Com_sprintf(cols[i][0], sizeof(cols[i][0]), "%s^7", cgs.clientinfo[rows[i].client].name);
        CG_DamageText(cols[i][1], sizeof(cols[i][1]), "given", rows[i].given, rows[i].givenHits);
        CG_DamageText(cols[i][2], sizeof(cols[i][2]), "taken", rows[i].taken, rows[i].takenHits);
        if (rows[i].health > 0) {
            Com_sprintf(cols[i][3], sizeof(cols[i][3]), "%i hp, %i armor remaining", rows[i].health, rows[i].armor);
        } else {
            Q_strncpyz(cols[i][3], rows[i].health ? "" : "killed", sizeof(cols[i][3]));
        }
        for (k = 0; k < 3; k++) {
            width[k] = MAX(width[k], CG_DrawStrlen(cols[i][k]));
        }
    }
    if (atoi(CG_Argv(2)) && damageLineCount < MAX_CLIENTS + 1) {
        Com_sprintf(damageLines[damageLineCount++], sizeof(damageLines[0]), "Round %i damage:", atoi(CG_Argv(1)));
    }
    for (i = 0; i < count && damageLineCount < MAX_CLIENTS + 1; i++) {
        char* line = damageLines[damageLineCount++];

        Q_strncpyz(line, "  ", sizeof(damageLines[0]));
        for (k = 0; k < 3; k++) {
            Q_strcat(line, sizeof(damageLines[0]), cols[i][k]);
            for (j = CG_DrawStrlen(cols[i][k]); j < width[k] + 3; j++) {
                Q_strcat(line, sizeof(damageLines[0]), " ");
            }
        }
        Q_strcat(line, sizeof(damageLines[0]), cols[i][3]);
    }
}

static int CG_ChatSenderByName(const char* text) {
    char clean[MAX_STRING_CHARS], name[MAX_QPATH];
    const char* start;
    int i, match = -1;

    Q_strncpyz(clean, text, sizeof(clean));
    start = CG_CleanPlayerName(clean);
    if (*start == '(' || *start == '[') start++;
    for (i = 0; i < MAX_CLIENTS; ++i) {
        const char* tail;
        if (!cgs.clientinfo[i].infoValid) continue;
        Q_strncpyz(name, cgs.clientinfo[i].name, sizeof(name));
        CG_CleanPlayerName(name);
        if (!*name || Q_stricmpn(start, name, (int)strlen(name))) continue;
        tail = start + strlen(name);
        if (start != clean) {
            if (*tail != (clean[0] == '(' ? ')' : ']')) continue;
            tail++;
        }
        if (*tail != ':' && strncmp(tail, " (", 2)) continue;
        if (match != -1) return -1;
        match = i;
    }
    return match;
}

static int CG_CopyPlayerChat(char* text, int size, qboolean team, qboolean* tell, qboolean* playerChat) {
    char message[MAX_STRING_CHARS], id[MAX_STRING_CHARS];
    const char *p, *digits;
    int sender = 0;

    trap_Argv(1, message, sizeof(message));
    trap_Argv(2, id, sizeof(id));
    // Q3A can send the slot separately. QL prefixes the message with the slot.
    digits = *id ? id : message;
    p = digits;
    while (*p >= '0' && *p <= '9' && sender < MAX_CLIENTS) sender = sender * 10 + (*p++ - '0');
    if (p == digits || sender >= MAX_CLIENTS || (*id ? *p != '\0' : *p != ' ')) {
        sender = -1;
    }
#ifdef CGAME_Q3A
    // An OSP nickname can itself start with digits and a space.
    if (!*id && sender >= 0 && CG_ChatSenderByName(message) >= 0) sender = -1;
    // OSP omits the slot. Require its chat separator or team position token
    // in addition to a resolved player name before showing it in con_chat.
    *playerChat = *id && sender >= 0;
    if (!*id && sender < 0) {
        *playerChat = strstr(message, "\x19: ") != NULL ||
                      (team && message[0] == '(' && strstr(message, ") (^I$") && strstr(message, "^N): "));
    }
#else
    *playerChat = sender >= 0;
    (void)team;
#endif
    p = !*id && sender >= 0 ? p + 1 : message;
    *tell = p[0] == '\x19' && p[1] == '[';
    if ((int)strlen(p) >= size) size = Q_UTF8_Start(p, size) + 1;
    Q_strncpyz(text, p, size);
    CG_RemoveChatEscapeChar(text);
    if (sender < 0) sender = CG_ChatSenderByName(text);
#ifdef CGAME_Q3A
    if (CG_OSPDisplayText(text, message, size, 0, qtrue) == message)
        Q_strncpyz(text, message, size);
#endif
    return sender;
}

enum {
    IGNORE_KILLER_STATS = 1,
    IGNORE_CHAT_FRAGGED = 2,
    IGNORE_SERVER_CHAT = 4,
    IGNORE_SERVER_PRINT = 8,
    IGNORE_SERVER_BCHAT = 16
};

static qboolean CG_IgnoreServerPrint(const char* message) {
    int mask = cg_ignoreServerMessages.integer;
    char plain[MAX_STRING_CHARS];
    const char* had;

    if (mask & IGNORE_SERVER_PRINT) return qtrue;
    if (!(mask & (IGNORE_KILLER_STATS | IGNORE_CHAT_FRAGGED))) return qfalse;

    Q_strncpyz(plain, message, sizeof(plain));
    CG_RemoveChatEscapeChar(plain);
    Q_CleanStr(plain);
    if ((mask & IGNORE_CHAT_FRAGGED) && Q_stristr(plain, "chat fragged")) return qtrue;
    if (mask & IGNORE_KILLER_STATS) {
        had = Q_stristr(plain, " had ");
        if (had && had != plain) {
            const char* value = had + 5;
            while (*value == ' ') value++;
            if (*value >= '0' && *value <= '9') return qtrue;
        }
    }
    return qfalse;
}

static void CG_ServerCommand(void) {
    const char* cmd;
    char text[MAX_SAY_TEXT + 64];

    cmd = CG_Argv(0);

    if (!cmd[0]) {
        return;
    }

#ifdef CGAME_Q3A
    if (!strcmp(cmd, "stuff")) {
        CG_Q3AAutoActionStuff();
        return;
    }
    // OSP switches the wire format of tinfo when the view list is nonempty.
    if (!strcmp(cmd, "viewlist")) {
        long long count;
        numSortedTeamPlayers = 0;
        cgs.q3aViewCount = 0;
        if (CG_Q3AStatsNumber(1, 0, TEAM_MAXOVERLAY, &count) && trap_Argc() == 2 + count) {
            cgs.q3aViewCount = (int)count;
        }
        return;
    }
    if (!strcmp(cmd, "viewactive")) {
        return;
    }
    if (!strcmp(cmd, "statsinfo")) {
        CG_ParseQ3AStatsInfo();
        return;
    }
    if (!strcmp(cmd, "xstats1")) {
        CG_ParseQ3AXStats();
        return;
    }
    if (!strcmp(cmd, "dstatus")) {
        CG_ParseQ3AFreezeStatus();
        return;
    }
#endif

    if (!strcmp(cmd, "cs")) {
        CG_ConfigStringModified();
        return;
    }

    if (!strcmp(cmd, "speekg") || !strcmp(cmd, "speekgen") || !strcmp(cmd, "speekoff") ||
        !strcmp(cmd, "speeki")) {
        CG_SpawnPeekServerCommand(cmd);
        return;
    }

    if (!strcmp(cmd, "screenshot")) {
        if (!cg.demoPlayback) {
            char name[MAX_QPATH];

            CG_SafeFileName(CG_Argv(1), name, sizeof(name), qfalse);
            trap_SendConsoleCommand(name[0] ? va("screenshotncJPEG \"%s\"\n", name) : "screenshotncJPEG\n");
            CG_QueueSaveNotice("Screenshot Saved\n");
        }
        return;
    }
    if (!strcmp(cmd, "record")) {
        if (!cg.demoPlayback) {
            char name[MAX_QPATH];

            CG_SafeFileName(CG_Argv(1), name, sizeof(name), qfalse);
            trap_SendConsoleCommand(name[0] ? va("record \"%s\"\n", name) : "record\n");
        }
        return;
    }
    if (!strcmp(cmd, "stoprecord")) {
        if (!cg.demoPlayback) {
            char demo[MAX_QPATH];

            trap_Cvar_VariableStringBuffer("cl_demoname", demo, sizeof(demo));
            trap_SendConsoleCommand("stoprecord; wait\n");
            if (demo[0]) {
                CG_QueueSaveNotice("Record Saved\n");
            }
        }
        return;
    }

    if (!strcmp(cmd, "cp")) {
        if (cg_drawCenterMessages.integer) {
            CG_CenterPrint(CG_Argv(1), cg.warmup ? WARMUP_PRINT_Y : 90, 0.4f);
        }
        return;
    }

    if (!strcmp(cmd, "pcp")) {
        if (cg_drawCenterMessages.integer) {
            CG_CenterPrint(CG_Argv(1), 90, 0.4f);
        }
        CG_Printf("%s\n", CG_Argv(1));
        return;
    }

    if (!strcmp(cmd, "print")) {
#ifdef CGAME_Q3A
        if (cgs.q3aReport.collecting && !cg.demoPlayback) {
            int offset = cgs.q3aReport.length;
            cgs.q3aReport.length += CG_Q3AReportText(cgs.q3aReport.text + offset,
                                                     (int)sizeof(cgs.q3aReport.text) - offset, CG_Argv(1));
        }
        CG_Q3ACheckStatsRejection(CG_Argv(1));
#endif
        cmd = CG_Argv(1);
        if (!Q_stricmpn(cmd, "vote failed", 11) || !Q_stricmpn(cmd, "team vote failed", 16)) {
            CG_AddBufferedSound(cgs.media.voteFailed);
        } else if (!Q_stricmpn(cmd, "vote passed", 11) || !Q_stricmpn(cmd, "team vote passed", 16)) {
            CG_AddBufferedSound(cgs.media.votePassed);
        }
        if (!CG_IgnoreServerPrint(cmd)) {
            CG_Printf("%s", cmd);
            if (cg_chatServerMessages.integer) CG_AddChat(CG_Argv(1), 0, 0);
        }
        return;
    }

    if (!strcmp(cmd, "chat") || !strcmp(cmd, "tchat")) {
        qboolean team = !strcmp(cmd, "tchat");
        qboolean tell, playerChat;
        int sender = CG_CopyPlayerChat(text, sizeof(text), team, &tell, &playerChat);
        uint64_t steamId = 0;

        if ((sender < 0 && (cg_ignoreServerMessages.integer & IGNORE_SERVER_CHAT)) ||
            (!team && cg_teamChatsOnly.integer) || CG_PlayerMuted(sender, qfalse) ||
            CG_ChatRepeated(sender, text) ||
            (sender >= 0 && trap_VoiceIsIgnored(cgs.clientinfo[sender].steamId))) {
            return;
        }
#ifndef CGAME_Q3A
        if (sender >= 0 && cgs.clientinfo[sender].infoValid) {
            steamId = cgs.clientinfo[sender].steamId;
        }
#endif
        if (playerChat && sender >= 0 && trap_ConsoleChat(text, sender, team ? 1 : tell ? 2 : 0, steamId)) {
            return;
        }
        if ((sender >= 0 || cg_chatServerMessages.integer) &&
            (team ? cg_teamChatBeep.integer : cg_chatbeep.integer)) {
            trap_S_StartLocalSound(cgs.media.talkSound, CHAN_LOCAL_SOUND);
        }
#ifndef CGAME_Q3A
        CG_ChatConsoleAvatar(sender);
#endif
        CG_Printf("%s\n", text);
        CG_StreamerChat(sender, team, text);
        if (sender < 0 && !cg_chatServerMessages.integer) return;
        if (team) CG_AddToTeamChat(text);
        CG_AddChatFrom(text, team, 0, sender);
        return;
    }

    if (!strcmp(cmd, "bchat")) {
        if (cg_ignoreServerMessages.integer & IGNORE_SERVER_BCHAT) return;
        Q_strncpyz(text, CG_Argv(1), MAX_SAY_TEXT);
        CG_RemoveChatEscapeChar(text);
        CG_Printf("%s\n", text);
        if (!cg_chatServerMessages.integer) return;
        trap_S_StartLocalSound(cgs.media.talkSound, CHAN_LOCAL_SOUND);
        CG_AddChat(text, 0, Com_Clamp(0, 3600, atoi(CG_Argv(2))) * 1000);
        return;
    }

    if (!strcmp(cmd, "clearChat")) {
        memset(cgs.teamChatMsgs, 0, sizeof(cgs.teamChatMsgs));
        cgs.teamChatPos = 0;
        CG_ClearChat();
        return;
    }

    if (!strcmp(cmd, "playSound")) {
        sfxHandle_t sfx = trap_S_RegisterSound(CG_Argv(1), qfalse);
        float volume = cgs.localServer ? 1.0f : s_playSoundVolume.value;

        if (sfx && volume > 0.0f) {
            trap_S_StartLocalSoundVolume(sfx, CHAN_LOCAL_SOUND, volume);
        }
        return;
    }

    if (!strcmp(cmd, "playMusic")) {
        trap_S_StartBackgroundTrack(CG_Argv(1), CG_Argv(2));
        return;
    }
    if (!strcmp(cmd, "stopMusic")) {
        trap_S_StopBackgroundTrack();
        return;
    }

    if (!strcmp(cmd, "clearSounds")) {
        trap_S_ClearSoundBuffer();
        return;
    }

    if (!strcmp(cmd, "priv")) {
        trap_Cvar_Set("ui_priv", CG_Argv(1));
        return;
    }

    if (!strcmp(cmd, "scores_ffa")) {
        CG_ParseScores_Ffa();
        return;
    }
    if (!strcmp(cmd, "scores_tdm")) {
        CG_ParseScores_Tdm();
        return;
    }
    if (!strcmp(cmd, "scores_ca")) {
        CG_ParseScores_Ca();
        return;
    }
    if (!strcmp(cmd, "scores_ca_ext")) {
        CG_ParseScores_Ca_Ext();
        return;
    }
    if (!strcmp(cmd, "scores_ctf")) {
        CG_ParseScores_Ctf();
        return;
    }
    if (!strcmp(cmd, "scores_ft")) {
        CG_ParseScores_Ft();
        return;
    }
    if (!strcmp(cmd, "scores_rr")) {
        CG_ParseScores_Rr();
        return;
    }
    if (!strcmp(cmd, "scores_race")) {
        CG_ParseScores_Race();
        return;
    }
    if (!strcmp(cmd, "smscores")) {
        CG_ParseSmScores();
        return;
    }
    if (!strcmp(cmd, "scores")) {
        CG_ParseScores();
        return;
    }

    if (!strcmp(cmd, "tdmstats")) {
        CG_ParseTeamStats_TDM();
        return;
    }
    if (!strcmp(cmd, "castats")) {
        CG_ParseTeamStats_CA();
        return;
    }
    if (!strcmp(cmd, "cadmg")) {
        CG_ParseDamageReport();
        return;
    }
    if (!strcmp(cmd, "ctfstats")) {
        CG_ParseTeamStats_CTF();
        return;
    }
    if (!strcmp(cmd, "acc")) {
        CG_ParseAccuracy();
        return;
    }
    if (!strcmp(cmd, "scores_duel")) {
        CG_ParseDuelScores();
        return;
    }
    if (!strcmp(cmd, "scores_ad") || !strcmp(cmd, "adscores")) {
        CG_InitScores();
        return;
    }
    if (!strcmp(cmd, "pstats")) {
        return;
    }

    if (!strcmp(cmd, "tinfo")) {
        CG_ParseTeamInfo();
        return;
    }

    if (!strcmp(cmd, "race_info")) {
        cg.race.active = (atoi(CG_Argv(1)) != 0);
        cg.race.startTime = atoi(CG_Argv(2));
        cg.race.lastTime = atoi(CG_Argv(3));
        cg.race.currentCheckPoint = atoi(CG_Argv(4));
        cg.race.nextCheckpointEnt = atoi(CG_Argv(5));
        cg.race.nextNextCheckpointEnt = atoi(CG_Argv(6));
        return;
    }
    if (!strcmp(cmd, "race_init")) {
        CG_RaceInit(1);
        return;
    }

    if (!Q_stricmpn(cmd, "complaint", 9)) {
        if (!cg.warmup) {
            cg.complaintClient = atoi(CG_Argv(1));
            cg.complaintEndTime = cg.time + (cg.complaintClient < 0 ? 10000 : 15000);
        }
        return;
    }

    if (!Q_stricmpn(cmd, "enable_vote_ui", 14)) {
        trap_Cvar_Set("ui_voteactive", "1");
        return;
    }
    if (!Q_stricmpn(cmd, "disable_vote_ui", 15)) {
        trap_Cvar_Set("ui_voteactive", "0");
        return;
    }

    if (!strcmp(cmd, "map_restart")) {
        CG_MapRestart();
        return;
    }

    if (Q_stricmp(cmd, "remapShader") == 0) {
        if (trap_Argc() == 4) {
            char shader1[MAX_QPATH];
            char shader2[MAX_QPATH];
            char shader3[MAX_QPATH];

            Q_strncpyz(shader1, CG_Argv(1), sizeof(shader1));
            Q_strncpyz(shader2, CG_Argv(2), sizeof(shader2));
            Q_strncpyz(shader3, CG_Argv(3), sizeof(shader3));

            trap_R_RemapShader(shader1, shader2, shader3);
        }
        return;
    }

    if (!strcmp(cmd, "loaddefered") || !strcmp(cmd, "loaddeferred")) {
        CG_LoadDeferredPlayers();
        return;
    }

    if (!strcmp(cmd, "clientLevelShot")) {
        cg.levelShot = qtrue;
        return;
    }

    CG_Printf("Unknown client game command: %s\n", cmd);
}

void CG_ExecuteNewServerCommands(int latestSequence) {
    while (cgs.serverCommandSequence < latestSequence) {
        if (trap_GetServerCommand(++cgs.serverCommandSequence)) {
            CG_ServerCommand();
        }
    }
}
