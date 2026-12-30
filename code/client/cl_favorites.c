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

#include "client.h"

#define FAVORITES_MAX 64
#define FAVORITES_EVERY 30000
#define FAVORITES_GAP 50
#define FAVORITES_SHOW 20000
#define FAVORITES_KEEP 120000
#define FAVORITES_AGAIN 600000
#define FAVORITES_EMPTY 2

typedef struct {
    netadr_t adr;
    int empty;
    int toldAt;
    qboolean told;
} favorite_t;

static cvar_t* cl_favoriteAlert;
static favorite_t favorites[FAVORITES_MAX];

static struct {
    int count;
    int next;
    int roundAt;
    int sendAt;
    int loadedFor;
    qboolean loaded;
    char challenge[24];
    qboolean shown;
    int shownAt;
    netadr_t adr;
    char name[64];
    int players;
    int maxPlayers;
} fav;

static void CL_FavoriteAdd(favorite_t* list, int* count, const netadr_t* adr) {
    int i;

    if (*count >= FAVORITES_MAX) {
        return;
    }
    for (i = 0; i < *count; i++) {
        if (NET_CompareAdr(list[i].adr, *adr)) {
            return;
        }
    }
    Com_Memset(&list[*count], 0, sizeof(list[0]));
    list[*count].adr = *adr;
    for (i = 0; i < fav.count; i++) {
        if (NET_CompareAdr(favorites[i].adr, *adr)) {
            list[*count] = favorites[i];
            break;
        }
    }
    (*count)++;
}

static qboolean CL_FavoriteAddress(const char* text, netadr_t* adr) {
    unsigned int a, b, c, d, port;

    if (sscanf(text, "%3u.%3u.%3u.%3u:%5u", &a, &b, &c, &d, &port) != 5 || a > 255 || b > 255 || c > 255 || d > 255 ||
        !port || port > 65535) {
        return qfalse;
    }
    Com_Memset(adr, 0, sizeof(*adr));
    adr->type = NA_IP;
    adr->ip[0] = (byte)a;
    adr->ip[1] = (byte)b;
    adr->ip[2] = (byte)c;
    adr->ip[3] = (byte)d;
    adr->port = BigShort((short)port);
    return qtrue;
}

static void CL_FavoritesFromLauncher(favorite_t* list, int* count) {
    char* text;
    const char* line;

    if (FS_ReadFile("launcher.toml", (void**)&text) <= 0 || !text) {
        return;
    }
    for (line = text; line; line = strchr(line, '\n') ? strchr(line, '\n') + 1 : NULL) {
        const char* s = line;
        netadr_t adr;

        if (Q_strncmp(s, "favorites", 9) || (s[9] != ' ' && s[9] != '=')) {
            continue;
        }
        for (s += 9; *s && *s != '\n'; s++) {
            if (*s >= '0' && *s <= '9' && (s[-1] == '"' || s[-1] == ',' || s[-1] == ' ') && CL_FavoriteAddress(s, &adr)) {
                CL_FavoriteAdd(list, count, &adr);
            }
        }
        break;
    }
    FS_FreeFile(text);
}

static void CL_FavoritesLoad(void) {
    static favorite_t list[FAVORITES_MAX];
    unsigned int ips[FAVORITES_MAX];
    unsigned short ports[FAVORITES_MAX];
    int count = 0, steam, i;

    steam = Steam_FavoriteServers(ips, ports, FAVORITES_MAX);
    for (i = 0; i < steam; i++) {
        netadr_t adr;

        Com_Memset(&adr, 0, sizeof(adr));
        adr.type = NA_IP;
        adr.ip[0] = (byte)(ips[i] >> 24);
        adr.ip[1] = (byte)(ips[i] >> 16);
        adr.ip[2] = (byte)(ips[i] >> 8);
        adr.ip[3] = (byte)ips[i];
        adr.port = BigShort((short)ports[i]);
        CL_FavoriteAdd(list, &count, &adr);
    }
    CL_FavoritesFromLauncher(list, &count);
    Com_Memcpy(favorites, list, count * sizeof(list[0]));
    fav.count = count;
    fav.loaded = qtrue;
    fav.loadedFor = cl.serverId;
    Com_DPrintf("Watching %i favorite servers\n", count);
}

static qboolean CL_FavoritesQuiet(void) {
    if (!cl_favoriteAlert->integer || clc.demoplaying || CL_QueueWaiting()) {
        return qtrue;
    }
    if (clc.state == CA_DISCONNECTED) {
        return qfalse;
    }
    return clc.state != CA_ACTIVE || !CL_QueueRemoteCanLeave() ? qtrue : qfalse;
}

void CL_FavoritesFrame(void) {
    if (fav.shown && cls.realtime - fav.shownAt > FAVORITES_KEEP) {
        fav.shown = qfalse;
    }
    if (CL_FavoritesQuiet()) {
        return;
    }
    if (fav.next >= fav.count) {
        byte random[8];

        if (fav.loaded && cls.realtime - fav.roundAt < FAVORITES_EVERY) {
            return;
        }
        fav.roundAt = cls.realtime;
        if (!fav.loaded || clc.state == CA_DISCONNECTED || fav.loadedFor != cl.serverId) {
            CL_FavoritesLoad();
        }
        fav.next = 0;
        Com_RandomBytes(random, sizeof(random));
        Com_sprintf(fav.challenge, sizeof(fav.challenge), "qzf%02x%02x%02x%02x%02x%02x%02x%02x", random[0], random[1],
                    random[2], random[3], random[4], random[5], random[6], random[7]);
    }
    if (fav.next < fav.count && cls.realtime - fav.sendAt >= FAVORITES_GAP) {
        const favorite_t* f = &favorites[fav.next++];

        if (clc.state != CA_ACTIVE || !NET_CompareAdr(f->adr, clc.serverAddress)) {
            fav.sendAt = cls.realtime;
            NET_OutOfBandPrint(NS_CLIENT, f->adr, "getinfo %s", fav.challenge);
        }
    }
}

qboolean CL_FavoriteInfo(netadr_t from, msg_t* msg) {
    int readcount = msg->readcount;
    int bit = msg->bit;
    char info[MAX_INFO_STRING];
    const char* humans;
    favorite_t* f;
    int players, i;

    if (!fav.challenge[0]) {
        return qfalse;
    }
    Q_strncpyz(info, MSG_ReadString(msg), sizeof(info));
    msg->readcount = readcount;
    msg->bit = bit;
    if (strcmp(Info_ValueForKey(info, "challenge"), fav.challenge)) {
        return qfalse;
    }
    for (i = 0; i < fav.count && !NET_CompareAdr(favorites[i].adr, from); i++) {
    }
    if (i == fav.count) {
        return qtrue;
    }
    f = &favorites[i];
    humans = Info_ValueForKey(info, "g_humanplayers");
    players = atoi(humans[0] ? humans : Info_ValueForKey(info, "clients"));
    if (players <= 0) {
        f->empty = MIN(f->empty + 1, FAVORITES_EMPTY);
        return qtrue;
    }
    if (f->empty >= FAVORITES_EMPTY && !fav.shown && !CL_FavoritesQuiet() &&
        (!f->told || cls.realtime - f->toldAt > FAVORITES_AGAIN)) {
        f->told = qtrue;
        f->toldAt = cls.realtime;
        fav.shown = qtrue;
        fav.shownAt = cls.realtime;
        fav.adr = from;
        fav.players = players;
        fav.maxPlayers = atoi(Info_ValueForKey(info, "sv_maxclients"));
        Q_strncpyz(fav.name, Info_ValueForKey(info, "hostname"), sizeof(fav.name));
        Q_CleanStr(fav.name);
        if (!fav.name[0]) {
            Q_strncpyz(fav.name, NET_AdrToStringwPort(from), sizeof(fav.name));
        }
        IN_FlashWindow(qtrue);
        Com_Printf("Someone joined %s (%i/%i). Type /joinfavorite to connect.\n", fav.name, fav.players, fav.maxPlayers);
    }
    f->empty = 0;
    return qtrue;
}

qboolean CL_FavoriteNotice(char* text, int size) {
    int key;

    if (!fav.shown || cls.realtime - fav.shownAt > FAVORITES_SHOW || CL_FavoritesQuiet()) {
        return qfalse;
    }
    key = Key_GetKey("joinfavorite");
    if (key >= 0) {
        Com_sprintf(text, size, "Someone joined %s (%i/%i). Press %s to connect.", fav.name, fav.players, fav.maxPlayers,
                    Key_KeynumToString(key));
    } else {
        Com_sprintf(text, size, "Someone joined %s (%i/%i). Type /joinfavorite to connect.", fav.name, fav.players,
                    fav.maxPlayers);
    }
    return qtrue;
}

static void CL_FavoriteJoin_f(void) {
    if (!fav.shown) {
        Com_Printf("No favorite server is waiting for you right now\n");
        return;
    }
    fav.shown = qfalse;
    Cbuf_ExecuteText(EXEC_INSERT, va("connect %s\n", NET_AdrToStringwPort(fav.adr)));
}

void CL_FavoritesInit(void) {
    cl_favoriteAlert = Cvar_Get("cl_favoriteAlert", "0", CVAR_ARCHIVE);
    Cmd_AddCommand("joinfavorite", CL_FavoriteJoin_f);
}

void CL_FavoritesShutdown(void) {
    Cmd_RemoveCommand("joinfavorite");
    Com_Memset(&fav, 0, sizeof(fav));
}
