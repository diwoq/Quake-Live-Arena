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
#include "../ui/ui_shared.h"
extern menuDef_t* menuScoreboard;
extern menuDef_t* menuEndScoreboard;

void CG_TargetCommand_f(void) {
    int targetNum;
    char test[4];

    targetNum = CG_CrosshairPlayer();
    if (targetNum == -1) {
        return;
    }

    trap_Argv(1, test, 4);
    trap_SendClientCommand(va("gc %i %i", targetNum, atoi(test)));
}

static void CG_SizeUp_f(void) {
    trap_Cvar_Set("cg_viewsize", va("%i", (int)(cg_viewsize.integer + 10)));
}

static void CG_SizeDown_f(void) {
    trap_Cvar_Set("cg_viewsize", va("%i", (int)(cg_viewsize.integer - 10)));
}

static void CG_Viewpos_f(void) {
    CG_Printf("(%i %i %i) : %i\n", (int)cg.refdef.vieworg[0],
              (int)cg.refdef.vieworg[1], (int)cg.refdef.vieworg[2],
              (int)cg.refdefViewAngles[YAW]);
}

void CG_ScoresDown_f(void) {
    CG_BuildSpectatorString();
#ifdef CGAME_Q3A
    cgs.q3aStatsPending = qtrue;
#endif
    if (cg.scoresRequestTime + 2000 < cg.time) {
        cg.scoresRequestTime = cg.time;
        trap_SendClientCommand("score");
        if (cg.showScores) {
            return;
        }
    }
    cg.showScores = qtrue;
}

static void CG_ScoresUp_f(void) {
    if (cg.showScores) {
        cg.showScores = qfalse;
    }
}

void Menu_Reset(void);

void CG_LoadHud_f(void) {
    char buff[1024];
    const char* hudSet;
    memset(buff, 0, sizeof(buff));

    String_Init();
    Menu_Reset();

    trap_Cvar_VariableStringBuffer("cg_hudFiles", buff, sizeof(buff));
    hudSet = buff;
    if (hudSet[0] == '\0') {
        hudSet = "ui/hud.txt";
    }

    CG_LoadMenus(hudSet);

    CG_ParseMenu("ui/intro.menu");
    CG_ParseMenu("ui/ingamescorenoteam.menu");
    CG_ParseMenu("ui/ingamescoreteam.menu");
    CG_ParseMenu("ui/endscorenoteam.menu");
    CG_ParseMenu("ui/endscoreteam.menu");
    CG_ParseMenu("ui/spectator.menu");
    CG_ParseMenu("ui/spectator_follow.menu");
    CG_ParseMenu("ui/comp_spectator.menu");
    CG_ParseMenu("ui/comp_spectator_follow.menu");
    CG_ParseMenu("ui/ingamestats.menu");
    CG_ParseMenu("ui/ingame_scoreboard_ffa.menu");
    CG_ParseMenu("ui/ingame_scoreboard_duel.menu");
    CG_ParseMenu("ui/ingame_scoreboard_tdm.menu");
    CG_ParseMenu("ui/ingame_scoreboard_ctf.menu");
    CG_ParseMenu("ui/ingame_scoreboard_ca.menu");
    CG_ParseMenu("ui/ingame_scoreboard_ft.menu");
    CG_ParseMenu("ui/ingame_scoreboard_dom.menu");
    CG_ParseMenu("ui/ingame_scoreboard_ad.menu");
    CG_ParseMenu("ui/ingame_scoreboard_rr.menu");
    CG_ParseMenu("ui/ingame_scoreboard_har.menu");
    CG_ParseMenu("ui/ingame_scoreboard_1fctf.menu");
    CG_ParseMenu("ui/ingame_scoreboard_race.menu");
    CG_ParseMenu("ui/end_scoreboard_ffa.menu");
    CG_ParseMenu("ui/end_scoreboard_duel.menu");
    CG_ParseMenu("ui/end_scoreboard_tdm.menu");
    CG_ParseMenu("ui/end_scoreboard_ctf.menu");
    CG_ParseMenu("ui/end_scoreboard_ca.menu");
    CG_ParseMenu("ui/end_scoreboard_ft.menu");
    CG_ParseMenu("ui/end_scoreboard_dom.menu");
    CG_ParseMenu("ui/end_scoreboard_ad.menu");
    CG_ParseMenu("ui/end_scoreboard_rr.menu");
    CG_ParseMenu("ui/end_scoreboard_har.menu");
    CG_ParseMenu("ui/end_scoreboard_1fctf.menu");
    CG_ParseMenu("ui/end_scoreboard_race.menu");

    CG_CacheMenus();
}

static void CG_scrollScoresDown_f(void) {
    if (menuScoreboard && cg.scoreBoardShowing) {
        Menu_ScrollFeeder(menuScoreboard, FEEDER_SCOREBOARD, qtrue);
        Menu_ScrollFeeder(menuScoreboard, FEEDER_REDTEAM_LIST, qtrue);
        Menu_ScrollFeeder(menuScoreboard, FEEDER_BLUETEAM_LIST, qtrue);
    }
}

static void CG_scrollScoresUp_f(void) {
    if (menuScoreboard && cg.scoreBoardShowing) {
        Menu_ScrollFeeder(menuScoreboard, FEEDER_SCOREBOARD, qfalse);
        Menu_ScrollFeeder(menuScoreboard, FEEDER_REDTEAM_LIST, qfalse);
        Menu_ScrollFeeder(menuScoreboard, FEEDER_BLUETEAM_LIST, qfalse);
    }
}

static void CG_TellTarget_f(void) {
    int clientNum;
    char command[128];
    char message[128];

    clientNum = CG_CrosshairPlayer();
    if (clientNum == -1) {
        return;
    }

    trap_Args(message, 128);
    Com_sprintf(command, 128, "tell %i %s", clientNum, message);
    trap_SendClientCommand(command);
}

static void CG_TellAttacker_f(void) {
    int clientNum;
    char command[128];
    char message[128];

    clientNum = CG_LastAttacker();
    if (clientNum == -1) {
        return;
    }

    trap_Args(message, 128);
    Com_sprintf(command, 128, "tell %i %s", clientNum, message);
    trap_SendClientCommand(command);
}

static void CG_VoiceTellTarget_f(void) {
    int clientNum;
    char command[128];
    char message[128];

    clientNum = CG_CrosshairPlayer();
    if (clientNum == -1) {
        return;
    }

    trap_Args(message, 128);
    Com_sprintf(command, 128, "vtell %i %s", clientNum, message);
    trap_SendClientCommand(command);
}

static void CG_VoiceTellAttacker_f(void) {
    int clientNum;
    char command[128];
    char message[128];

    clientNum = CG_LastAttacker();
    if (clientNum == -1) {
        return;
    }

    trap_Args(message, 128);
    Com_sprintf(command, 128, "vtell %i %s", clientNum, message);
    trap_SendClientCommand(command);
}

static void CG_NextTeamMember_f(void) {
    CG_SelectNextPlayer();
}

static void CG_PrevTeamMember_f(void) {
    CG_SelectPrevPlayer();
}

static void CG_NextOrder_f(void) {
    clientInfo_t* ci = cgs.clientinfo + cg.snap->ps.clientNum;
    if (ci) {
        if (!ci->teamLeader && sortedTeamPlayers[cg_currentSelectedPlayer.integer] != cg.snap->ps.clientNum) {
            return;
        }
    }
    if (cgs.currentOrder < TEAMTASK_CAMP) {
        cgs.currentOrder++;

        if (cgs.currentOrder == TEAMTASK_RETRIEVE) {
            if (!CG_OtherTeamHasFlag()) {
                cgs.currentOrder++;
            }
        }

        if (cgs.currentOrder == TEAMTASK_ESCORT) {
            if (!CG_YourTeamHasFlag()) {
                cgs.currentOrder++;
            }
        }

    } else {
        cgs.currentOrder = TEAMTASK_OFFENSE;
    }
    cgs.orderPending = qtrue;
    cgs.orderTime = cg.time + 3000;
}

static void CG_ConfirmOrder_f(void) {
    trap_SendConsoleCommand(va("cmd vtell %d %s\n", cgs.acceptLeader, VOICECHAT_YES));
    trap_SendConsoleCommand("+button5; wait; -button5");
    if (cg.time < cgs.acceptOrderTime) {
        trap_SendClientCommand(va("teamtask %d\n", cgs.acceptTask));
        cgs.acceptOrderTime = 0;
    }
}

static void CG_DenyOrder_f(void) {
    trap_SendConsoleCommand(va("cmd vtell %d %s\n", cgs.acceptLeader, VOICECHAT_NO));
    trap_SendConsoleCommand("+button6; wait; -button6");
    if (cg.time < cgs.acceptOrderTime) {
        cgs.acceptOrderTime = 0;
    }
}

static void CG_TaskOffense_f(void) {
    if (cgs.gametype == GT_CTF || cgs.gametype == GT_1FCTF) {
        trap_SendConsoleCommand(va("cmd vsay_team %s\n", VOICECHAT_ONGETFLAG));
    } else {
        trap_SendConsoleCommand(va("cmd vsay_team %s\n", VOICECHAT_ONOFFENSE));
    }
    trap_SendClientCommand(va("teamtask %d\n", TEAMTASK_OFFENSE));
}

static void CG_TaskDefense_f(void) {
    trap_SendConsoleCommand(va("cmd vsay_team %s\n", VOICECHAT_ONDEFENSE));
    trap_SendClientCommand(va("teamtask %d\n", TEAMTASK_DEFENSE));
}

static void CG_TaskPatrol_f(void) {
    trap_SendConsoleCommand(va("cmd vsay_team %s\n", VOICECHAT_ONPATROL));
    trap_SendClientCommand(va("teamtask %d\n", TEAMTASK_PATROL));
}

static void CG_TaskCamp_f(void) {
    trap_SendConsoleCommand(va("cmd vsay_team %s\n", VOICECHAT_ONCAMPING));
    trap_SendClientCommand(va("teamtask %d\n", TEAMTASK_CAMP));
}

static void CG_TaskFollow_f(void) {
    trap_SendConsoleCommand(va("cmd vsay_team %s\n", VOICECHAT_ONFOLLOW));
    trap_SendClientCommand(va("teamtask %d\n", TEAMTASK_FOLLOW));
}

static void CG_TaskRetrieve_f(void) {
    trap_SendConsoleCommand(va("cmd vsay_team %s\n", VOICECHAT_ONRETURNFLAG));
    trap_SendClientCommand(va("teamtask %d\n", TEAMTASK_RETRIEVE));
}

static void CG_TaskEscort_f(void) {
    trap_SendConsoleCommand(va("cmd vsay_team %s\n", VOICECHAT_ONFOLLOWCARRIER));
    trap_SendClientCommand(va("teamtask %d\n", TEAMTASK_ESCORT));
}

static void CG_TaskOwnFlag_f(void) {
    trap_SendConsoleCommand(va("cmd vsay_team %s\n", VOICECHAT_IHAVEFLAG));
}

static void CG_TauntKillInsult_f(void) {
    trap_SendConsoleCommand("cmd vsay kill_insult\n");
}

static void CG_TauntPraise_f(void) {
    trap_SendConsoleCommand("cmd vsay praise\n");
}

static void CG_TauntTaunt_f(void) {
    trap_SendConsoleCommand("cmd vtaunt\n");
}

static void CG_TauntDeathInsult_f(void) {
    trap_SendConsoleCommand("cmd vsay death_insult\n");
}

static void CG_TauntGauntlet_f(void) {
    trap_SendConsoleCommand("cmd vsay kill_gauntlet\n");
}

static void CG_TaskSuicide_f(void) {
    int clientNum;
    char command[128];

    clientNum = CG_CrosshairPlayer();
    if (clientNum == -1) {
        return;
    }

    Com_sprintf(command, 128, "tell %i suicide", clientNum);
    trap_SendClientCommand(command);
}

static void CG_StartOrbit_f(void) {
    char var[MAX_TOKEN_CHARS];

    trap_Cvar_VariableStringBuffer("developer", var, sizeof(var));
    if (!atoi(var)) {
        return;
    }
    if (cg_cameraOrbit.value != 0) {
        trap_Cvar_Set("cg_cameraOrbit", "0");
        trap_Cvar_Set("cg_thirdPerson", "0");
    } else {
        trap_Cvar_Set("cg_cameraOrbit", "5");
        trap_Cvar_Set("cg_thirdPerson", "1");
        trap_Cvar_Set("cg_thirdPersonAngle", "0");
        trap_Cvar_Set("cg_thirdPersonRange", "100");
    }
}

static void CG_DropFlag_f(void) {
    if (cgs.gametype != GT_CTF && cgs.gametype != GT_1FCTF && cgs.gametype != GT_HARVESTER) {
        CG_Printf("DropFlag is not available in non-flag gametypes.\n");
        return;
    }
    trap_SendClientCommand("dropflag");
}

static void CG_DropPowerup_f(void) {
    if ((int)cgs.gametype < GT_TEAM) {
        CG_Printf("DropPowerup is not available in non-team gametypes.\n");
        return;
    }
    if (cgs.gametype == GT_CA || cgs.gametype == GT_DOMINATION || cgs.gametype == GT_HARVESTER ||
        cgs.gametype == GT_RACE) {
        CG_Printf("DropPowerup is not available in %s.\n", gametypeDisplayNames[cgs.gametype]);
        return;
    }
    if (cgs.dmflags & DF_INSTAGIB) {
        CG_Printf("DropPowerup is not available in InstaGib.\n");
        return;
    }
    trap_SendClientCommand("droppowerup");
}

static void CG_DropRune_f(void) {
    if (cgs.gametype == GT_RACE) {
        CG_Printf("DropRune not available in %s.\n", gametypeDisplayNames[GT_RACE]);
        return;
    }
    trap_SendClientCommand("droprune");
}

static void CG_DropWeapon_f(void) {
    if ((int)cgs.gametype < GT_TEAM) {
        CG_Printf("DropWeapon is not available in non-team gametypes.\n");
        return;
    }
    if (cgs.gametype == GT_CA || cgs.gametype == GT_DOMINATION || cgs.gametype == GT_HARVESTER ||
        cgs.gametype == GT_RACE) {
        CG_Printf("DropWeapon is not available in %s.\n", gametypeDisplayNames[cgs.gametype]);
        return;
    }
    if (cgs.dmflags & DF_INSTAGIB) {
        CG_Printf("DropWeapon is not available in InstaGib.\n");
        return;
    }
    trap_SendClientCommand("dropweapon");
}

#ifndef CGAME_Q3A
static void CG_Readyup_f(void) {
    if ((cg.warmup != 0 && cg.snap != NULL && cg.snap->ps.persistant[PERS_TEAM] != TEAM_SPECTATOR) ||
        cg.predictedPlayerState.pm_type == PM_INTERMISSION) {
        trap_SendClientCommand("readyup");
    }
}
#endif

#ifdef CGAME_Q3A
const clientInfo_t* CG_Q3AMenuPlayer(void) {
    const clientInfo_t* ci;
    if (!cg.snap || cg.demoPlayback || cg.intermissionStarted == 1 ||
        cg.snap->ps.pm_type == PM_INTERMISSION || cg.clientNum < 0 || cg.clientNum >= MAX_CLIENTS) {
        return NULL;
    }
    ci = &cgs.clientinfo[cg.clientNum];
    return ci->infoValid && !ci->q3aCoach ? ci : NULL;
}

static void CG_Q3AMenuTeam_f(void) {
    const clientInfo_t* ci = CG_Q3AMenuPlayer();
    const char* action = CG_Argv(1);
    qboolean teams = cgs.gametype >= GT_TEAM;

    if (ci) {
        if (!Q_stricmp(action, "auto") && ci->team == TEAM_SPECTATOR) {
            // OSP recognizes "any" explicitly. BaseQ3A falls through to PickTeam.
            trap_SendClientCommand(teams ? "team any" : "team free");
        } else if (!Q_stricmp(action, "red") && teams && ci->team != TEAM_RED) {
            trap_SendClientCommand("team red");
        } else if (!Q_stricmp(action, "blue") && teams && ci->team != TEAM_BLUE) {
            trap_SendClientCommand("team blue");
        } else if (!Q_stricmp(action, "spectator") && ci->team != TEAM_SPECTATOR) {
            trap_SendClientCommand("team spectator");
        }
    }
    CG_CloseMenus();
}
#endif

static void CG_Team_f(void) {
    char message[128];
    char command[128];

    trap_Args(message, 128);
    Com_sprintf(command, 128, "team %s", message);
    cg.pendingFollow = cg_specAutoFollow.integer && cg.showJoinMenu &&
                       (!Q_stricmp(message, "s") || !Q_stricmp(message, "spectator"));
    trap_SendClientCommand(command);
    CG_CloseMenus();
}

static void CG_Forfeit_f(void) {
    if (cgs.gametype != GT_FFA && cgs.gametype != GT_RACE && cgs.gametype != GT_RR) {
        trap_SendClientCommand("forfeit");
        return;
    }
    if ((int)cgs.gametype < GT_RR + 1) {
        CG_Printf("Forfeit is not available in %s.\n", gametypeDisplayNames[cgs.gametype]);
    } else {
        CG_Printf("Forfeit is not available in %s.\n", "Unknown Gametype");
    }
}

static void CG_Ragequit_f(void) {
    trap_SendClientCommand("ragequit");
    cg.disconnectRequest = 2;
}

unsigned int g_colorWheel[26];
vec3_t g_colorWheelNormalized[26];

void CG_InitColorWheel(void) {
    int i;

    for (i = 0; i < 26; i++) {
        float hue = i * 360.0f / 26.0f;
        float r, g, b;
        float f, q, t;
        int sector;

        sector = (int)(hue / 60.0f);
        f = hue / 60.0f - sector;
        q = 1.0f - f;
        t = f;

        switch (sector) {
        case 0:  r = 1.0f; g = t;    b = 0.0f; break;
        case 1:  r = q;    g = 1.0f; b = 0.0f; break;
        case 2:  r = 0.0f; g = 1.0f; b = t;    break;
        case 3:  r = 0.0f; g = q;    b = 1.0f; break;
        case 4:  r = t;    g = 0.0f; b = 1.0f; break;
        case 5:  r = 1.0f; g = 0.0f; b = q;    break;
        default: r = 1.0f; g = 0.0f; b = 0.0f; break;
        }

        g_colorWheelNormalized[i][0] = r;
        g_colorWheelNormalized[i][1] = g;
        g_colorWheelNormalized[i][2] = b;

        g_colorWheel[i] = ((unsigned int)(r * 255.0f + 0.5f) << 24)
                        | ((unsigned int)(g * 255.0f + 0.5f) << 16)
                        | ((unsigned int)(b * 255.0f + 0.5f) << 8)
                        | 0xFF;
    }
}

static void CG_SetEnemyTeamColor(const char *prefix) {
    char args[128];
    char colorHex[128];
    int len;
    int i;

    trap_Args(args, 128);

    if (args[0] == '\0') {
        char current[128];
        memset(current, 0, sizeof(current));
        trap_Cvar_VariableStringBuffer(va("cg_%scolor", prefix), current, 127);
        CG_Printf("Current %s color: %s\n", prefix, current);
        return;
    }

    len = strlen(args);
    if (len > 3) {
        len = 3;
    }

    trap_Cvar_Set(va("cg_%scolor", prefix), args);

    for (i = 0; i < len; i++) {
        if (args[i] != '\0') {
            int ch = (args[i] >= 'A' && args[i] <= 'Z') ? args[i] + 32 : args[i];
            int idx = ch - 'a';
            if (idx < 0 || idx > 25) {
                idx = 0;
            }

            Com_sprintf(colorHex, sizeof(colorHex), "0x%08x", g_colorWheel[idx]);

            if (i == 0) {
                trap_Cvar_Set(va("cg_%sHeadColor", prefix), colorHex);
                trap_Cvar_Set(va("cg_%sUpperColor", prefix), colorHex);
                trap_Cvar_Set(va("cg_%sLowerColor", prefix), colorHex);
            } else if (i == 1) {
                trap_Cvar_Set(va("cg_%sUpperColor", prefix), colorHex);
                trap_Cvar_Set(va("cg_%sLowerColor", prefix), colorHex);
            } else if (i == 2) {
                trap_Cvar_Set(va("cg_%sHeadColor", prefix), colorHex);
                trap_Cvar_Set(va("cg_%sLowerColor", prefix), colorHex);
            }
        }
    }
}

static void CG_SetTeamColor_f(void) {
    CG_SetEnemyTeamColor("team");
}

static void CG_SetEnemyColor_f(void) {
    CG_SetEnemyTeamColor("enemy");
}

static void CG_ChatDown_f(void) {
    if (!cg.chatHistoryShowing) {
        cg.chatHistoryShowing = qtrue;
    }
}

static void CG_ChatUp_f(void) {
    if (cg.chatHistoryShowing) {
        cg.chatHistoryShowing = qfalse;
    }
}

static void CG_ToggleChatHistory_f(void) {
    cg.chatHistoryShowing = !cg.chatHistoryShowing;
}

void CG_ClearChat(void) {
    memset(cg.chatLines, 0, sizeof(cg.chatLines));
    memset(&cg.currentChatLine, 0, sizeof(cg.currentChatLine));
    cg.chatIndex = MAX_CHAT_LINES - 1;
    cg.chatSlideStart = 0;
}

static void CG_ChatImageNotice(const char* text, char* out, int outSize) {
    char url[256];
    char color[9] = "";
    int o = 0, n;

    while (*text && o < outSize - 1) {
        int rgb;
        int token = CG_TextColorToken(text, &rgb);
        if (token) {
            if (token >= outSize - o)
                break;
            memcpy(out + o, text, token);
#ifdef CGAME_Q3A
            if (!cgs.q3aPhysics.osp || rgb >= 0)
#endif
            {
                memcpy(color, text, token);
                color[token] = '\0';
            }
            text += token;
            o += token;
            continue;
        } else if ((*text == 'h' || *text == 'H') &&
                   (!Q_stricmpn(text, "http://", 7) || !Q_stricmpn(text, "https://", 8))) {
            for (n = 0; n < (int)sizeof(url) - 1 && text[n] > ' ' && text[n] != '"' && text[n] != '^'; n++) {
                url[n] = text[n];
            }
            url[n] = '\0';
            if (trap_WebImageLink(url)) {
                text += n;
                Q_strncpyz(out + o, S_COLOR_WHITE "sent an image.", outSize - o);
                o += (int)strlen(out + o);
                if (*color && *text && *text != '\n' && (int)strlen(color) < outSize - o) {
                    Q_strncpyz(out + o, color, outSize - o);
                    o += strlen(color);
                }
                continue;
            }
        }
        out[o++] = *text++;
    }
    out[o] = '\0';
}

#define SAVE_NOTICE_DELAY_MS 500
#define MAX_SAVE_NOTICES 4

static struct {
    char text[MAX_SAY_TEXT];
    int showAt;
} cg_saveNotices[MAX_SAVE_NOTICES];

void CG_QueueSaveNotice(const char* text) {
    int i;

    for (i = 0; i < MAX_SAVE_NOTICES; i++) {
        if (!cg_saveNotices[i].showAt) {
            Q_strncpyz(cg_saveNotices[i].text, text, sizeof(cg_saveNotices[i].text));
            cg_saveNotices[i].showAt = trap_Milliseconds() + SAVE_NOTICE_DELAY_MS;
            return;
        }
    }
}

void CG_RunSaveNotices(void) {
    int i;
    int now = trap_Milliseconds();

    for (i = 0; i < MAX_SAVE_NOTICES; i++) {
        if (cg_saveNotices[i].showAt && now >= cg_saveNotices[i].showAt) {
            cg_saveNotices[i].showAt = 0;
            CG_AddChat(cg_saveNotices[i].text, 0, 0);
        }
    }
}

void CG_AddChat(const char *rawText, int teamOnly, int extraTime) {
    CG_AddChatFrom(rawText, teamOnly, extraTime, -1);
}

void CG_AddChatFrom(const char *rawText, int teamOnly, int extraTime, int sender) {
    char text[MAX_SAY_TEXT + 64];
    int len;
    int size;

    CG_ChatImageNotice(rawText, text, sizeof(text));
    len = strlen(text);
    size = (cg.intermissionStarted == 1) ? 0x49 : 0xff;

    if (cg.currentChatLine.startTime != 0) {
        cg.chatIndex = (cg.chatIndex + 1) % MAX_CHAT_LINES;
        memcpy(&cg.chatLines[cg.chatIndex], &cg.currentChatLine, sizeof(cg.currentChatLine));
    }

    cg.currentChatLine.startTime = cg.time;
    cg.currentChatLine.endTime = cg.time + 2000 + extraTime;
    cg.currentChatLine.teamOnly = teamOnly;
    cg.currentChatLine.fadeTime = cg.time;
    cg.currentChatLine.sender = sender;
    cg.currentChatLine.steamId = (sender >= 0 && sender < MAX_CLIENTS) ? cgs.clientinfo[sender].steamId : 0;
    cg.currentChatLine.avatar = (sender >= 0 && sender < MAX_CLIENTS) ? cgs.clientinfo[sender].avatar : 0;
    cg.currentChatLine.icon = (sender >= 0 && sender < MAX_CLIENTS) ? cgs.clientinfo[sender].modelIcon : 0;
    cg.chatSlideStart = cg.time;
    cg.chatSlideKey = cg.time;
    cg.chatSlideIn = qtrue;

    if (len >= size) {
        size = Q_UTF8_Start(text, size) + 1;
    } else if (len > 0 && text[len - 1] == '\n') {
        size = len;
    }
#ifdef CGAME_Q3A
    if (cgs.q3aPhysics.osp)
        size = Q_OSPTextByteLimit(text, size - 1) + 1;
#endif
    Q_strncpyz(cg.currentChatLine.text, text, size);
}

static chatLine_t* CG_ChatLine(int n) {
    chatLine_t* line;

    if (cg.currentChatLine.startTime) {
        if (n == 0) {
            return &cg.currentChatLine;
        }
        n--;
    }
    if (n < 0 || n >= MAX_CHAT_LINES) {
        return NULL;
    }
    line = &cg.chatLines[(cg.chatIndex - n + MAX_CHAT_LINES) % MAX_CHAT_LINES];
    return line->startTime ? line : NULL;
}

static int CG_ChatLineHold(const chatLine_t* line) {
    int extra = line->endTime - line->startTime - 2000;

    return CHAT_FADEDELAY + (extra > 0 ? extra : 0);
}

static qboolean CG_ChatLineShowing(const chatLine_t* line) {
    return (cg.time < line->fadeTime + CHAT_FADEIN + CG_ChatLineHold(line) + CHAT_FADEOUT) ? qtrue : qfalse;
}

#define CHAT_TEXT_SHRINK 0.9f
#define CHAT_MAX_SCALE 0.44f
#define CHAT_LINE_HEIGHT (13.0f * ch_chatScale.value * chatGrow)

static float chatGrow = 1.0f;

#define MAX_CHAT_ROWS 6

static int CG_WrapChat(const char* text, float scale, float width, char rows[MAX_CHAT_ROWS][CHAT_LINE_TEXT]) {
    char color = 0;
    int count = 0;

    while (*text && count < MAX_CHAT_ROWS) {
        char* row = rows[count];
        int len = 0, space = 0, spaceAt = 0, i = 0, next;
        char spaceColor = color;

        if (color && count) {
            row[len++] = Q_COLOR_ESCAPE;
            row[len++] = color;
        }
        for (; text[i]; i = next) {
            next = Q_IsColorString(text + i) ? i + 2 : Q_UTF8_Next(text, i);
            if (next <= i || len + next - i >= CHAT_LINE_TEXT) {
                break;
            }
            if (text[i] == ' ' && i) {
                space = len;
                spaceAt = i + 1;
                spaceColor = color;
            }
            memcpy(row + len, text + i, next - i);
            row[len + next - i] = '\0';
            if (i && count < MAX_CHAT_ROWS - 1 && CG_DrawTextWidth(row, scale, CHAT_LINE_TEXT, 1) > width) {
                break;
            }
            len += next - i;
            if (Q_IsColorString(text + i)) {
                color = text[i + 1];
            }
        }
        if (text[i] && space) {
            len = space;
            i = spaceAt;
            color = spaceColor;
        }
        row[len] = '\0';
        if (!i) {
            break;
        }
        text += i;
        count++;
    }
    return count;
}

static int CG_DrawChatLine(float x, float y, float scale, float* color, chatLine_t* line, int style) {
    static char rows[MAX_CHAT_ROWS][CHAT_LINE_TEXT];
    qhandle_t pic = 0;
    qhandle_t flag = 0;
    float size;
    int count = 0;
    int i;

    if (cg_chatWidth.value > 0.0f) {
        count = CG_WrapChat(line->text, scale, cg_chatWidth.value, rows);
        if (count > 1) {
            y -= (count - 1) * CHAT_LINE_HEIGHT;
        }
    }

    if (cg_drawProfileImages.integer && line->sender >= 0 && line->sender < MAX_CLIENTS) {
        if (line->steamId) {
            pic = trap_SteamAvatar(line->steamId);
            line->avatar = pic ? pic : line->avatar;
        }
        pic = line->avatar ? line->avatar : line->icon;
        flag = CG_ClubFlag(line->steamId);
    }
    if (pic || flag) {
        size = CG_DrawTextCapHeight(scale, 1) + 3.0f;
        trap_R_SetColor(color);
        if (pic) {
            CG_DrawPic(x, y - size + 1.5f, size, size, pic);
            x += size + 3.0f;
        }
        if (flag) {
            int iw, ih;
            float fh = size * 0.8f;
            float fw = fh;

            if (trap_R_ShaderImageSize(flag, &iw, &ih) && iw > 0 && ih > 0) {
                fw = fh * (float)iw / (float)ih;
            }
            CG_DrawPic(x, y - size + 1.5f + (size - fh) * 0.5f, fw, fh, flag);
            x += fw + 3.0f;
        }
        trap_R_SetColor(NULL);
    }
    if (ch_chatScale.value > 1.0f || chatGrow > 1.0f) {
        float room = MAX(640.0f, 480.0f * cgs.glconfig.vidWidth / cgs.glconfig.vidHeight) - x;
        float width = count > 1 ? 0.0f : CG_DrawTextWidth(line->text, scale, 256, 1);

        for (i = 0; count > 1 && i < count; i++) {
            width = MAX(width, CG_DrawTextWidth(rows[i], scale, 256, 1));
        }
        if (width > room && room > 0.0f) {
            scale *= room / width;
        }
    }
    if (count > 1) {
        for (i = 0; i < count; i++) {
#ifdef CGAME_Q3A
            if (cg_drawEmojis.integer && strchr(rows[i], ':')) {
                chatLine_t part = *line;
                Q_strncpyz(part.text, rows[i], sizeof(part.text));
                if (i) part.sender = -1;
                if (CG_DrawEmojiChat(&part, x, y + i * CHAT_LINE_HEIGHT, scale, color, style)) continue;
            }
#endif
            CG_DrawText(x, y + i * CHAT_LINE_HEIGHT, 1, scale, color, rows[i], 0, 256, style);
        }
        return count;
    }
#ifdef CGAME_Q3A
    if (cg_drawEmojis.integer && CG_DrawEmojiChat(line, x, y, scale, color, style)) return 1;
#endif
    CG_DrawText(x, y, 1, scale, color, line->text, 0, 256, style);
    return 1;
}

static void CG_DrawCpmaChat(float x, float bottom, float scale) {
    vec4_t color = {1.0f, 1.0f, 1.0f, 1.0f};
    int lines = ch_chatLines.integer;
    chatLine_t* line;
    chatLine_t* anchor = NULL;
    float slide = 0.0f;
    int n, row;

    if (lines <= 0) {
        return;
    }
    if (lines > MAX_CHAT_LINES) {
        lines = MAX_CHAT_LINES;
    }

    line = CG_ChatLine(lines);
    if (line && CG_ChatLineShowing(line) &&
        cg.time - line->fadeTime - CHAT_FADEIN - CG_ChatLineHold(line) < 0) {
        line->fadeTime = cg.time - CHAT_FADEIN - CG_ChatLineHold(line);
    }
    for (n = lines + 1; (line = CG_ChatLine(n)) != NULL; n++) {
        if (CG_ChatLineShowing(line)) {
            line->fadeTime = cg.time - CHAT_FADEIN - CG_ChatLineHold(line) - CHAT_FADEOUT;
        }
    }

    for (n = 0; n < lines && (line = CG_ChatLine(n)) != NULL; n++) {
        if (CG_ChatLineShowing(line)) {
            anchor = line;
            break;
        }
    }
    if (cg.chatSlideStart &&
        (cg.time >= cg.chatSlideStart + CHAT_FADEOUT || !anchor || anchor->startTime != cg.chatSlideKey)) {
        cg.chatSlideStart = 0;
    }
    if (!cg.chatSlideStart && anchor &&
        CG_CpmaFadingOut(anchor->fadeTime, CHAT_FADEIN, CG_ChatLineHold(anchor), CHAT_FADEOUT)) {
        cg.chatSlideStart = cg.time;
        cg.chatSlideKey = anchor->startTime;
        cg.chatSlideIn = qfalse;
    }
    if (cg.chatSlideStart) {
        slide = CG_CpmaSlide(cg.chatSlideStart, CHAT_FADEOUT);
        if (cg.chatSlideIn) {
            slide = 1.0f - slide;
        }
    }

    CG_SetWidescreen(WIDESCREEN_LEFT);
    for (n = 0, row = 0; n <= lines && (line = CG_ChatLine(n)) != NULL; n++) {
        if (!CG_ChatLineShowing(line)) {
            continue;
        }
        color[3] = CG_CpmaFade(line->fadeTime, CHAT_FADEIN, CG_ChatLineHold(line), CHAT_FADEOUT);
        row += CG_DrawChatLine(x, bottom + CHAT_LINE_HEIGHT * (slide - row), scale, color, line, 3);
    }
    CG_SetWidescreen(WIDESCREEN_STRETCH);
}

static float CG_ChatHistoryFade(qboolean shown) {
    float target;

    if (shown != cg.chatHistoryWasShown) {
        target = cg.chatHistoryWasShown ? 1.0f : 0.0f;
        cg.chatHistoryFrom += (target - cg.chatHistoryFrom) *
                              CG_CpmaSlide(cg.chatHistoryToggle, cg.chatHistoryWasShown ? CHAT_FADEIN : CHAT_FADEOUT);
        cg.chatHistoryWasShown = shown;
        cg.chatHistoryToggle = cg.time;
    }
    target = shown ? 1.0f : 0.0f;
    return cg.chatHistoryFrom +
           (target - cg.chatHistoryFrom) * CG_CpmaSlide(cg.chatHistoryToggle, shown ? CHAT_FADEIN : CHAT_FADEOUT);
}

static void CG_DrawChatHistory(float x, float bottom, float scale, int lines, float shown) {
    vec4_t color = {1.0f, 1.0f, 1.0f, 1.0f};
    int style = lines > 10 ? 0 : 3;
    chatLine_t* line;
    float slide = 0.0f;
    int n, row = 0;

    if (cg.chatSlideStart && cg.chatSlideIn && cg.time < cg.chatSlideStart + CHAT_FADEOUT) {
        slide = 1.0f - CG_CpmaSlide(cg.chatSlideStart, CHAT_FADEOUT);
    }
    CG_SetWidescreen(WIDESCREEN_LEFT);
    for (n = 0; n <= lines && (line = CG_ChatLine(n)) != NULL; n++) {
        float in = (float)(cg.time - line->startTime) / CHAT_FADEIN;
        float alpha = shown * (in < 0.0f ? 0.0f : in > 1.0f ? 1.0f : in);

        if (n < ch_chatLines.integer && CG_ChatLineShowing(line)) {
            float chat = CG_CpmaFade(line->fadeTime, CHAT_FADEIN, CG_ChatLineHold(line), CHAT_FADEOUT);

            if (chat > alpha) {
                alpha = chat;
            }
        }
        if (alpha <= 0.0f) {
            row++;
            continue;
        }
        color[3] = alpha;
        row += CG_DrawChatLine(x, bottom + CHAT_LINE_HEIGHT * (slide - row), scale, color, line, n ? style : 3);
    }
    CG_SetWidescreen(WIDESCREEN_STRETCH);
}

void CG_DrawChat(float x, float y, float w, float h, float scale) {
    float bottom = y + h;
    int lines = cg_chatHistoryLength.integer;
    int style;
    int i;

    (void)w;

    if (scale == 0.0f || scale < 0.1f) {
        scale = 0.1f;
    } else if (scale > CHAT_MAX_SCALE) {
        scale = CHAT_MAX_SCALE;
    }
    chatGrow = MAX(1.0f, scale / CHAT_STANDARD_SCALE);
    scale *= CHAT_TEXT_SHRINK * ch_chatScale.value;

    if (cg.currentChatLine.startTime != 0 && cg.time > cg.currentChatLine.endTime) {
        cg.chatIndex = (cg.chatIndex + 1) % MAX_CHAT_LINES;
        memcpy(&cg.chatLines[cg.chatIndex], &cg.currentChatLine, sizeof(cg.currentChatLine));
        memset(&cg.currentChatLine, 0, sizeof(cg.currentChatLine));
    }

    if (ch_animateScroll.integer) {
        qboolean shown = (cg.chatHistoryShowing || cg.scoreBoardShowing) ? qtrue : qfalse;
        float fade = CG_ChatHistoryFade(shown);

        if (shown) {
            cg.chatHistoryRows = cg.predictedPlayerState.pm_type == PM_INTERMISSION ? 4
                                 : cg.scoreBoardShowing ? 2 : lines;
        }
        if (fade > 0.0f) {
            CG_DrawChatHistory(x, bottom, scale, cg.chatHistoryRows, fade);
        } else {
            CG_DrawCpmaChat(x, bottom, scale);
        }
        return;
    }

    if (cg.currentChatLine.startTime != 0) {
        CG_SetWidescreen(WIDESCREEN_LEFT);
        bottom -= CHAT_LINE_HEIGHT * (CG_DrawChatLine(x, bottom, scale, colorWhite, &cg.currentChatLine, 3) - 1);
        CG_SetWidescreen(WIDESCREEN_STRETCH);
    }

    if (cg.predictedPlayerState.pm_type == PM_INTERMISSION) {
        lines = 4;
    } else if (cg.scoreBoardShowing) {
        lines = 2;
    }

    if ((cg.chatHistoryShowing || cg.scoreBoardShowing) && lines > 0) {
        i = cg.chatIndex;
        style = (lines > 10) ? 0 : 3;
        do {
            bottom -= CHAT_LINE_HEIGHT;
            CG_SetWidescreen(WIDESCREEN_LEFT);
            bottom -= CHAT_LINE_HEIGHT * (CG_DrawChatLine(x, bottom, scale, colorWhite, &cg.chatLines[i], style) - 1);
            CG_SetWidescreen(WIDESCREEN_STRETCH);
            if (--i < 0) {
                i = MAX_CHAT_LINES - 1;
            }
        } while (--lines);
    }
}

static void CG_Print_f(void) {
    char text[1024];
    char arg[MAX_TOKEN_CHARS];
    int i;
    int argc;

    text[0] = '\0';

    argc = trap_Argc();
    for (i = 1; i < argc; i++) {
        trap_Argv(i, arg, sizeof(arg));
        if (strlen(text) + strlen(arg) + 2 < sizeof(text)) {
            Q_strcat(text, sizeof(text), arg);
            Q_strcat(text, sizeof(text), " ");
        }
    }
    CG_AddChat(text, 0, 0);
}

static void CG_UpdateNotice_f(void) {
    char text[1024];
    char arg[MAX_TOKEN_CHARS];
    int i;

    text[0] = '\0';
    for (i = 1; i < trap_Argc(); i++) {
        trap_Argv(i, arg, sizeof(arg));
        if (strlen(text) + strlen(arg) + 2 < sizeof(text)) {
            Q_strcat(text, sizeof(text), arg);
            Q_strcat(text, sizeof(text), " ");
        }
    }
    CG_AddChat(text, 0, 8000);
}

static void CG_Kill_f(void) {
    cg.killRequested = qtrue;
    trap_SendClientCommand("kill");
}

typedef struct muteEntry_s {
    struct muteEntry_s* next;
    char key[MAX_QPATH + 8];
    char name[MAX_QPATH];
} muteEntry_t;

typedef struct {
    const char* path;
    muteEntry_t* head;
} muteList_t;

static muteList_t chatMutes = {"chatfilter.txt", NULL};
static muteList_t taskMutes = {"teamtaskfilter.txt", NULL};

static muteEntry_t** CG_FindMute(muteList_t* list, const char* key) {
    muteEntry_t** link = &list->head;
    while (*link && Q_stricmp((*link)->key, key)) {
        link = &(*link)->next;
    }
    return link;
}

static qboolean CG_AddMute(muteList_t* list, const char* key, const char* name) {
    muteEntry_t* entry = malloc(sizeof(*entry));
    if (!entry) {
        CG_Printf("^1Cannot allocate mute entry.\n");
        return qfalse;
    }
    Q_strncpyz(entry->key, key, sizeof(entry->key));
    Q_strncpyz(entry->name, name, sizeof(entry->name));
    entry->next = list->head;
    list->head = entry;
    return qtrue;
}

static void CG_RemoveMute(muteEntry_t** link) {
    muteEntry_t* entry = *link;
    *link = entry->next;
    free(entry);
}

void CG_ClearMuteLists(void) {
    while (chatMutes.head) CG_RemoveMute(&chatMutes.head);
    while (taskMutes.head) CG_RemoveMute(&taskMutes.head);
}

static void CG_LoadMutes(muteList_t* list) {
    fileHandle_t file;
    int len = trap_FS_FOpenFile(list->path, &file, FS_READ);
    char *data, *line, *end;

    if (!file) return;
    if (len <= 0 || len > 1024 * 1024) {
        trap_FS_FCloseFile(file);
        return;
    }
    data = malloc(len + 1);
    if (data) {
        trap_FS_Read(data, len, file);
        data[len] = '\0';
        for (line = data; *line; line = end) {
            end = line + strcspn(line, "\r\n");
            if (*end) *end++ = '\0';
            char* name = list == &chatMutes && !Q_stricmpn(line, "steam:", 6) ? strchr(line, '\t') : NULL;
            if (name) *name++ = '\0';
            if (*line && strlen(line) < sizeof(list->head->key) && !*CG_FindMute(list, line) &&
                !CG_AddMute(list, line, name ? name : "")) break;
        }
        free(data);
    }
    trap_FS_FCloseFile(file);
}

static void CG_SaveMutes(const muteList_t* list) {
    fileHandle_t file;
    muteEntry_t* entry;

    trap_FS_FOpenFile(list->path, &file, FS_WRITE);
    if (!file) {
        CG_Printf("^1Could not save %s. Changes apply to this session only.\n", list->path);
        return;
    }
    for (entry = list->head; entry; entry = entry->next) {
        trap_FS_Write(entry->key, (int)strlen(entry->key), file);
        if (*entry->name) {
            trap_FS_Write("\t", 1, file);
            trap_FS_Write(entry->name, (int)strlen(entry->name), file);
        }
        trap_FS_Write("\n", 1, file);
    }
    trap_FS_FCloseFile(file);
}

// Keep the original teamtaskfilter.txt format. Chat keys distinguish IDs from numeric names.
static const char* CG_MuteKey(const clientInfo_t* ci, qboolean tasks) {
    if (tasks) return ci->name;
    if (ci->steamId) return va("steam:%llu", (unsigned long long)ci->steamId);
    return va("name:%s", ci->name);
}

qboolean CG_PlayerMuted(int clientNum, qboolean tasks) {
    const clientInfo_t* ci;
    if (clientNum < 0 || clientNum >= MAX_CLIENTS) return qfalse;
    ci = &cgs.clientinfo[clientNum];
    return ci->infoValid && *CG_FindMute(tasks ? &taskMutes : &chatMutes, CG_MuteKey(ci, tasks)) != NULL;
}

char* CG_CleanPlayerName(char* text) {
#ifdef CGAME_Q3A
    const char* src = text;
    char* dst = text;
    while (*src) {
        int token = Q_OSPColorToken(src, NULL);
        if (token) {
            src += token;
        } else {
            if ((byte)*src >= ' ') *dst++ = *src;
            src++;
        }
    }
    *dst = 0;
    return text;
#else
    return Q_CleanStr(text);
#endif
}

static void CG_RawPlayerName(const char* in, char* out, int max)
{
    int i, l;
    qboolean fix_color = qfalse;

    l = 0;
    for (i = 0; in[i] && l < max - 5; ++i) {
        out[l++] = in[i];
        if (fix_color) {
            out[l++] = '^';
            out[l++] = '7';
            out[l++] = in[i];
            fix_color = qfalse;
        }
        if (in[i] == '^') {
            out[l++] = '^';
            if ((in[i + 1] >= '0' && in[i + 1] <= '9') ||
                (in[i + 1] >= 'a' && in[i + 1] <= 'z') ||
                (in[i + 1] >= 'A' && in[i + 1] <= 'Z'))
                fix_color = qtrue;
        }
    }
    out[l] = '\0';
}

static int CG_MutePlayerArg(const char* cmd) {
    const char* arg = CG_Argv(1);
    int p = 0;

    if (trap_Argc() != 2 || !*arg) {
        CG_Printf("usage: %s <player ID>\n", cmd);
        return -1;
    }
    while (*arg >= '0' && *arg <= '9' && p < MAX_CLIENTS) p = p * 10 + (*arg++ - '0');
    if (*arg || p >= MAX_CLIENTS || !cgs.clientinfo[p].infoValid) {
        CG_Printf("^1Wrong player ID\n");
        return -1;
    }
    return p;
}

static void CG_PrintMuteList(const char* cmd, qboolean tasks, qboolean voice) {
    char name[MAX_QPATH], raw[MAX_QPATH * 6];
    int p;

    CG_Printf("^7| ^1ID ^7| ^5%-24s ^7| ^5Muted ^7| ^5Player name raw\n", "Player name");
    CG_Printf("^7--------------------------------------------------------------------\n");
    for (p = 0; p < MAX_CLIENTS; ++p) {
        qboolean muted;
        if (!cgs.clientinfo[p].infoValid) continue;
        if (!voice)
            muted = CG_PlayerMuted(p, tasks);
        else if (cgs.clientinfo[p].steamId)
            muted = trap_VoiceIsIgnored(cgs.clientinfo[p].steamId);
        else
            muted = trap_VoicePlayerMuted(p);
        Q_strncpyz(name, cgs.clientinfo[p].name, sizeof(name));
        CG_RawPlayerName(name, raw, sizeof(raw));
        CG_Printf("^7| ^1%2d ^7| %-24s ^7|  %s  ^7| %s\n", p, CG_CleanPlayerName(name),
                  muted ? "^1Yes" : "^2No ", raw);
    }
    CG_Printf("\nusage: %s <player ID>\n", cmd);
}

static void CG_Mute_f(void) {
    char cmd[32], name[MAX_QPATH];
    const char* key;
    int p = 0;
    qboolean tasks, mute;
    muteList_t* list;
    muteEntry_t** link;

    trap_Argv(0, cmd, sizeof(cmd));
    tasks = !Q_stricmp(cmd, "mutetasks") || !Q_stricmp(cmd, "unmutetasks");
    mute = !Q_stricmp(cmd, "mute") || !Q_stricmp(cmd, "mutetasks");
    list = tasks ? &taskMutes : &chatMutes;
    if (trap_Argc() == 1) {
        CG_PrintMuteList(cmd, tasks, qfalse);
        return;
    }

    p = CG_MutePlayerArg(cmd);
    if (p < 0) return;
    key = CG_MuteKey(&cgs.clientinfo[p], tasks);
    if (!*key || strpbrk(key, "\r\n")) return;
    link = CG_FindMute(list, key);
    if (mute && !*link) {
        const char* label = !tasks && cgs.clientinfo[p].steamId ? cgs.clientinfo[p].name : "";
        if (strpbrk(label, "\r\n") || !CG_AddMute(list, key, label)) return;
        CG_SaveMutes(list);
    } else if (!mute && *link) {
        CG_RemoveMute(link);
        CG_SaveMutes(list);
    }
    Q_strncpyz(name, cgs.clientinfo[p].name, sizeof(name));
    CG_Printf("%sPlayer %s %s %s\n", mute ? "^1" : "^2", CG_CleanPlayerName(name),
              tasks ? "team tasks are" : "is", mute ? "muted" : "unmuted");
}

static void CG_ClientMute_f(void) {
    char cmd[32];
    int clientNum;
    qboolean toggle, mute;

    trap_Argv(0, cmd, sizeof(cmd));
    if (trap_Argc() == 1) {
        CG_PrintMuteList(cmd, qfalse, qtrue);
        return;
    }
    clientNum = CG_MutePlayerArg(cmd);
    if (clientNum < 0) return;
    toggle = !Q_stricmp(cmd, "clientmute");
    mute = !Q_stricmp(cmd, "voipmute");
    if (!cgs.clientinfo[clientNum].steamId) {
#ifdef CGAME_Q3A
        trap_SendConsoleCommand(va("voip %s %i\n", toggle ? "toggle" : (mute ? "ignore" : "unignore"), clientNum));
#else
        CG_Printf("%s" S_COLOR_WHITE " has no Steam ID and can't be muted.\n", cgs.clientinfo[clientNum].name);
#endif
        return;
    }
    if (toggle || trap_VoiceIsIgnored(cgs.clientinfo[clientNum].steamId) != mute)
        trap_VoiceToggleIgnore(cgs.clientinfo[clientNum].steamId);
    CG_Printf("%s" S_COLOR_WHITE " %s.\n", cgs.clientinfo[clientNum].name,
              trap_VoiceIsIgnored(cgs.clientinfo[clientNum].steamId) ? "muted" : "unmuted");
}

#ifdef CGAME_Q3A
static void CG_WStatsDown_f(void) {
    cg.showWStats = qtrue;
}

static void CG_WStatsUp_f(void) {
    cg.showWStats = qfalse;
    cg.wstats.tracking = qfalse;
}
#endif

static void CG_AccDown_f(void) {
#ifndef CGAME_Q3A
    if (cg.snap->ps.pm_type != PM_SPECTATOR || (cg.snap->ps.pm_flags & PMF_FOLLOW)) {
        if (cg.accRequestTime + 1000 < cg.time) {
            cg.accRequestTime = cg.time;
            trap_SendClientCommand("acc");
        }
        cg.accShowing = qtrue;
    }
#endif
}

static void CG_AccUp_f(void) {
    if (cg.accShowing) {
        cg.accShowing = qfalse;
    }
}

static void CG_PStatsDown_f(void) {
    if (cg.snap->ps.pm_type != PM_SPECTATOR || (cg.snap->ps.pm_flags & PMF_FOLLOW)) {
        if (cg.pstatsRequestTime + 1000 < cg.time) {
            cg.pstatsRequestTime = cg.time;
            trap_SendClientCommand("pstats");
        }
        cg.pstatsShowing = qtrue;
    }
}

static void CG_PStatsUp_f(void) {
    if (cg.pstatsShowing) {
        cg.pstatsShowing = qfalse;
    }
}

typedef struct {
    char* cmd;
    void (*function)(void);
} consoleCommand_t;

static consoleCommand_t commands[] = {
    {"viewpos", CG_Viewpos_f},
    {"+scores", CG_ScoresDown_f},
    {"-scores", CG_ScoresUp_f},
#ifdef CGAME_Q3A
    {"+wstats", CG_WStatsDown_f},
    {"-wstats", CG_WStatsUp_f},
#endif
    {"+acc", CG_AccDown_f},
    {"-acc", CG_AccUp_f},
    {"+pstats", CG_PStatsDown_f},
    {"-pstats", CG_PStatsUp_f},
    {"+zoom", CG_ZoomDown_f},
    {"-zoom", CG_ZoomUp_f},
    {"sizeup", CG_SizeUp_f},
    {"sizedown", CG_SizeDown_f},
    {"weapnext", CG_NextWeapon_f},
    {"weapprev", CG_PrevWeapon_f},
    {"weapon", CG_Weapon_f},
    {"tell_target", CG_TellTarget_f},
    {"tell_attacker", CG_TellAttacker_f},
    {"vtell_target", CG_VoiceTellTarget_f},
    {"vtell_attacker", CG_VoiceTellAttacker_f},
    {"tcmd", CG_TargetCommand_f},
    {"loadhud", CG_LoadHud_f},
    {"hudedit", CG_HudEdit_f},
    {"hudedit_save", CG_HudEdit_Save_f},
    {"hudedit_move", CG_HudEdit_Move_f},
    {"hudedit_anchor", CG_HudEdit_Anchor_f},
    {"hudedit_set", CG_HudEdit_Set_f},
    {"hudedit_undo", CG_HudEdit_Undo_f},
    {"nextTeamMember", CG_NextTeamMember_f},
    {"prevTeamMember", CG_PrevTeamMember_f},
    {"nextOrder", CG_NextOrder_f},
    {"confirmOrder", CG_ConfirmOrder_f},
    {"denyOrder", CG_DenyOrder_f},
    {"taskOffense", CG_TaskOffense_f},
    {"taskDefense", CG_TaskDefense_f},
    {"taskPatrol", CG_TaskPatrol_f},
    {"taskCamp", CG_TaskCamp_f},
    {"taskFollow", CG_TaskFollow_f},
    {"taskRetrieve", CG_TaskRetrieve_f},
    {"taskEscort", CG_TaskEscort_f},
    {"taskSuicide", CG_TaskSuicide_f},
    {"taskOwnFlag", CG_TaskOwnFlag_f},
    {"tauntKillInsult", CG_TauntKillInsult_f},
    {"tauntPraise", CG_TauntPraise_f},
    {"tauntTaunt", CG_TauntTaunt_f},
    {"tauntDeathInsult", CG_TauntDeathInsult_f},
    {"tauntGauntlet", CG_TauntGauntlet_f},
    {"startOrbit", CG_StartOrbit_f},
    {"loaddeferred", CG_LoadDeferredPlayers},
    {"dropflag", CG_DropFlag_f},
    {"droppowerup", CG_DropPowerup_f},
    {"droprune", CG_DropRune_f},
    {"dropweapon", CG_DropWeapon_f},
    {"+chat", CG_ChatDown_f},
    {"-chat", CG_ChatUp_f},
#ifndef CGAME_Q3A
    {"readyup", CG_Readyup_f},
#endif
    {"team", CG_Team_f},
#ifdef CGAME_Q3A
    {"q3a_menuTeam", CG_Q3AMenuTeam_f},
#endif
    {"togglechathistory", CG_ToggleChatHistory_f},    {"forfeit", CG_Forfeit_f},
    {"ragequit", CG_Ragequit_f},
    {"setteamcolor", CG_SetTeamColor_f},
    {"setenemycolor", CG_SetEnemyColor_f},
    {"print", CG_Print_f},
    {"updatenotice", CG_UpdateNotice_f},
    {"kill", CG_Kill_f},
    {"mute", CG_Mute_f},
    {"unmute", CG_Mute_f},
    {"clientmute", CG_ClientMute_f},
    {"voipmute", CG_ClientMute_f},
    {"voipunmute", CG_ClientMute_f},
    {"split", CG_Split_f},
    {"splitnext", CG_SplitNext_f},
#ifdef CGAME_Q3A
    {"tAttack", CG_TeamTaskMarkOffense},
    {"tDefence", CG_TeamTaskMarkDefence},
    {"tWatch", CG_TeamTaskMarkWatch},
    {"tYes", CG_TeamTaskMarkYes},
    {"tNo", CG_TeamTaskMarkNo},
    {"tThanks", CG_TeamTaskMarkThanks},
    {"tMedic", CG_TeamTaskMarkMedic},
    {"tLocation", CG_TeamTaskMarkLocation},
    {"tHere", CG_TeamTaskMarkHere},
    {"tWarn", CG_TeamTaskMarkWarn},
    {"tPickup", CG_TeamTaskMarkPickup},
    {"tShowDead", CG_TeamTaskMarkShowDead},
    {"tSmart", CG_TeamTaskMarkSend},
    {"+ttwheel", CG_SelwheelMarkStart},
    {"-ttwheel", CG_SelwheelMarkStop},
    {"ttwheelclose", CG_SelwheelMarkClose},
    {"mutetasks", CG_Mute_f},
    {"unmutetasks", CG_Mute_f},
    {"emojilist", CG_EmojiList_f},
    {"teamTaskHelp", CG_TeamTaskHelp_f},
    {"teamTaskClients", CG_TeamTaskClients_f},
#endif
};

qboolean CG_ConsoleCommand(void) {
    const char* cmd;
    int i;

    cmd = CG_Argv(0);

    if (cg.pendingFollow && (!Q_stricmp(cmd, "follow") || !Q_stricmp(cmd, "follownext") ||
                             !Q_stricmp(cmd, "followprev"))) {
        cg.pendingFollow = qfalse;
    }

    for (i = 0; i < ARRAY_LEN(commands); i++) {
        if (!Q_stricmp(cmd, commands[i].cmd)) {
            commands[i].function();
            return qtrue;
        }
    }

    return qfalse;
}

void CG_InitConsoleCommands(void) {
    int i;

    CG_ClearMuteLists();
    CG_LoadMutes(&chatMutes);
#ifdef CGAME_Q3A
    CG_LoadMutes(&taskMutes);
#endif

    for (i = 0; i < ARRAY_LEN(commands); i++) {
        trap_AddCommand(commands[i].cmd);
    }

    trap_AddCommand("abort");
    trap_AddCommand("addadmin");
    trap_AddCommand("addbot");
    trap_AddCommand("addmod");
    trap_AddCommand("addscore");
    trap_AddCommand("addteamscore");
    trap_AddCommand("allready");
#ifdef CGAME_Q3A
    trap_AddCommand("ready");
    trap_AddCommand("unready");
#endif
    trap_AddCommand("ban");
    trap_AddCommand("callvote");
    trap_AddCommand("demote");
    trap_AddCommand("dropflag");
    trap_AddCommand("droppowerup");
    trap_AddCommand("droprune");
    trap_AddCommand("dropweapon");
    trap_AddCommand("follow");
    trap_AddCommand("forfeit");
    trap_AddCommand("give");
    trap_AddCommand("god");
    trap_AddCommand("kill");
    trap_AddCommand("levelshot");
    trap_AddCommand("listaccess");
    trap_AddCommand("loaddeferred");
    trap_AddCommand("lock");
    trap_AddCommand("notarget");
    trap_AddCommand("noclip");
    trap_AddCommand("opsay");
    trap_AddCommand("pause");
    trap_AddCommand("players");
    trap_AddCommand("put");
    trap_AddCommand("ragequit");
    trap_AddCommand("rcon");
    trap_AddCommand("reload_access");
    trap_AddCommand("say");
    trap_AddCommand("say_team");
    trap_AddCommand("setmatchtime");
    trap_AddCommand("setviewpos");
    trap_AddCommand("spec");
    trap_AddCommand("team");
    trap_AddCommand("tell");
    trap_AddCommand("tempban");
    trap_AddCommand("timein");
    trap_AddCommand("timeout");
    trap_AddCommand("unban");
    trap_AddCommand("unlock");
    trap_AddCommand("unpause");
    trap_AddCommand("vote");
}
