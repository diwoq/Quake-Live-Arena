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
#include "../sys/sys_loadlib.h"

#define MUSIC_PLAYERS 8
#define MUSIC_NAME 256

static cvar_t* cl_pauseMusic;
static Q_ATOMIC int musicWanted, musicDone, musicBusy;

#if defined(_WIN32) && defined(_MSC_VER)
#ifndef COBJMACROS
#define COBJMACROS
#endif
#include <windows.h>
#include <roapi.h>
#include <winstring.h>
#include <asyncinfo.h>
#include <windows.media.control.h>

typedef __x_ABI_CWindows_CMedia_CControl_CIGlobalSystemMediaTransportControlsSessionManagerStatics musicStatics_t;
typedef __x_ABI_CWindows_CMedia_CControl_CIGlobalSystemMediaTransportControlsSessionManager musicManager_t;
typedef __x_ABI_CWindows_CMedia_CControl_CIGlobalSystemMediaTransportControlsSession musicSession_t;
typedef __x_ABI_CWindows_CMedia_CControl_CIGlobalSystemMediaTransportControlsSessionPlaybackInfo musicInfo_t;
typedef __FIAsyncOperation_1_Windows__CMedia__CControl__CGlobalSystemMediaTransportControlsSessionManager musicManagerOp_t;
typedef __FIVectorView_1_Windows__CMedia__CControl__CGlobalSystemMediaTransportControlsSession musicList_t;

static const IID musicStaticsId = {0x2050c4ee, 0x11a0, 0x57de, {0xae, 0xd7, 0xc9, 0x7c, 0x70, 0x33, 0x82, 0x45}};
static const IID musicAsyncId = {0x00000036, 0x0000, 0x0000, {0xc0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x46}};

static wchar_t musicPaused[MUSIC_PLAYERS][MUSIC_NAME];
static int musicPausedCount;

static struct {
    void* lib;
    HRESULT(WINAPI* Initialize)(RO_INIT_TYPE type);
    void(WINAPI* Uninitialize)(void);
    HRESULT(WINAPI* GetFactory)(HSTRING name, REFIID iid, void** factory);
    HRESULT(WINAPI* StringReference)(PCWSTR text, UINT32 length, HSTRING_HEADER* header, HSTRING* string);
    PCWSTR(WINAPI* StringBuffer)(HSTRING string, UINT32* length);
    HRESULT(WINAPI* StringDelete)(HSTRING string);
} ro;

static qboolean Music_Load(void) {
    if (!ro.lib) {
        ro.lib = Sys_LoadLibrary("combase.dll");
        if (!ro.lib) {
            return qfalse;
        }
        *(void**)&ro.Initialize = Sys_LoadFunction(ro.lib, "RoInitialize");
        *(void**)&ro.Uninitialize = Sys_LoadFunction(ro.lib, "RoUninitialize");
        *(void**)&ro.GetFactory = Sys_LoadFunction(ro.lib, "RoGetActivationFactory");
        *(void**)&ro.StringReference = Sys_LoadFunction(ro.lib, "WindowsCreateStringReference");
        *(void**)&ro.StringBuffer = Sys_LoadFunction(ro.lib, "WindowsGetStringRawBuffer");
        *(void**)&ro.StringDelete = Sys_LoadFunction(ro.lib, "WindowsDeleteString");
    }
    return (qboolean)(ro.Initialize && ro.Uninitialize && ro.GetFactory && ro.StringReference && ro.StringBuffer &&
                      ro.StringDelete);
}

static qboolean Music_Wait(IUnknown* operation) {
    IAsyncInfo* info = NULL;
    AsyncStatus status = Started;
    int tries;

    if (FAILED(IUnknown_QueryInterface(operation, &musicAsyncId, (void**)&info))) {
        return qfalse;
    }
    for (tries = 0; tries < 200 && SUCCEEDED(IAsyncInfo_get_Status(info, &status)) && status == Started; tries++) {
        Sleep(10);
    }
    IAsyncInfo_Release(info);
    return (qboolean)(status == Completed);
}

static musicList_t* Music_List(void) {
    static const wchar_t name[] = L"Windows.Media.Control.GlobalSystemMediaTransportControlsSessionManager";
    HSTRING_HEADER header;
    HSTRING string;
    musicStatics_t* statics = NULL;
    musicManagerOp_t* operation = NULL;
    musicManager_t* manager = NULL;
    musicList_t* list = NULL;

    if (FAILED(ro.StringReference(name, (UINT32)ARRAY_LEN(name) - 1, &header, &string)) ||
        FAILED(ro.GetFactory(string, &musicStaticsId, (void**)&statics))) {
        return NULL;
    }
    if (SUCCEEDED(__x_ABI_CWindows_CMedia_CControl_CIGlobalSystemMediaTransportControlsSessionManagerStatics_RequestAsync(
            statics, &operation))) {
        if (Music_Wait((IUnknown*)operation) &&
            SUCCEEDED(__FIAsyncOperation_1_Windows__CMedia__CControl__CGlobalSystemMediaTransportControlsSessionManager_GetResults(
                operation, &manager)) &&
            manager) {
            __x_ABI_CWindows_CMedia_CControl_CIGlobalSystemMediaTransportControlsSessionManager_GetSessions(manager, &list);
            IUnknown_Release((IUnknown*)manager);
        }
        IUnknown_Release((IUnknown*)operation);
    }
    IUnknown_Release((IUnknown*)statics);
    return list;
}

static int Music_Status(musicSession_t* session) {
    musicInfo_t* info = NULL;
    __x_ABI_CWindows_CMedia_CControl_CGlobalSystemMediaTransportControlsSessionPlaybackStatus status =
        GlobalSystemMediaTransportControlsSessionPlaybackStatus_Closed;

    if (SUCCEEDED(__x_ABI_CWindows_CMedia_CControl_CIGlobalSystemMediaTransportControlsSession_GetPlaybackInfo(session, &info)) &&
        info) {
        __x_ABI_CWindows_CMedia_CControl_CIGlobalSystemMediaTransportControlsSessionPlaybackInfo_get_PlaybackStatus(info, &status);
        IUnknown_Release((IUnknown*)info);
    }
    return (int)status;
}

static void Music_Name(musicSession_t* session, wchar_t* out) {
    HSTRING name = NULL;
    const wchar_t* text;
    UINT32 length = 0;

    out[0] = 0;
    if (FAILED(__x_ABI_CWindows_CMedia_CControl_CIGlobalSystemMediaTransportControlsSession_get_SourceAppUserModelId(session,
                                                                                                                      &name))) {
        return;
    }
    text = ro.StringBuffer(name, &length);
    if (text && length < MUSIC_NAME) {
        memcpy(out, text, length * sizeof(*out));
        out[length] = 0;
    }
    ro.StringDelete(name);
}

static void Music_Apply(qboolean pause) {
    wchar_t name[MUSIC_NAME];
    musicList_t* list;
    unsigned count = 0, i;
    int j;

    if (!pause && !musicPausedCount) {
        return;
    }
    if (!Music_Load() || FAILED(ro.Initialize(RO_INIT_MULTITHREADED))) {
        return;
    }
    if (pause) {
        musicPausedCount = 0;
    }
    list = Music_List();
    if (list) {
        __FIVectorView_1_Windows__CMedia__CControl__CGlobalSystemMediaTransportControlsSession_get_Size(list, &count);
    }
    for (i = 0; i < count; i++) {
        musicSession_t* session = NULL;
        __FIAsyncOperation_1_boolean* operation = NULL;
        int status;

        if (FAILED(__FIVectorView_1_Windows__CMedia__CControl__CGlobalSystemMediaTransportControlsSession_GetAt(list, i, &session)) ||
            !session) {
            continue;
        }
        Music_Name(session, name);
        status = Music_Status(session);
        if (pause && name[0] && status == GlobalSystemMediaTransportControlsSessionPlaybackStatus_Playing &&
            musicPausedCount < MUSIC_PLAYERS) {
            __x_ABI_CWindows_CMedia_CControl_CIGlobalSystemMediaTransportControlsSession_TryPauseAsync(session, &operation);
            if (operation && Music_Wait((IUnknown*)operation)) {
                wcscpy(musicPaused[musicPausedCount++], name);
            }
        } else if (!pause && status == GlobalSystemMediaTransportControlsSessionPlaybackStatus_Paused) {
            for (j = 0; j < musicPausedCount && wcscmp(musicPaused[j], name); j++) {
            }
            if (j < musicPausedCount) {
                __x_ABI_CWindows_CMedia_CControl_CIGlobalSystemMediaTransportControlsSession_TryPlayAsync(session, &operation);
                if (operation) {
                    Music_Wait((IUnknown*)operation);
                }
            }
        }
        if (operation) {
            IUnknown_Release((IUnknown*)operation);
        }
        IUnknown_Release((IUnknown*)session);
    }
    if (list) {
        IUnknown_Release((IUnknown*)list);
    }
    if (!pause) {
        musicPausedCount = 0;
    }
    ro.Uninitialize();
}

#elif defined(__linux__)

#define MUSIC_PREFIX "org.mpris.MediaPlayer2."
#define MUSIC_PATH "/org/mpris/MediaPlayer2"
#define MUSIC_PLAYER "org.mpris.MediaPlayer2.Player"
#define MUSIC_STRING ((int)'s')
#define MUSIC_ARRAY ((int)'a')
#define MUSIC_VARIANT ((int)'v')

typedef struct {
    void* space[32];
} musicIter_t;

static char musicPaused[MUSIC_PLAYERS][MUSIC_NAME];
static int musicPausedCount;

static struct {
    void* lib;
    void* (*Get)(int type, void* error);
    void (*ExitOnDisconnect)(void* bus, unsigned int exit);
    void (*Close)(void* bus);
    void (*Unref)(void* bus);
    void* (*Call)(const char* name, const char* path, const char* interface, const char* method);
    unsigned int (*Append)(void* message, int type, ...);
    void* (*Send)(void* bus, void* message, int timeout, void* error);
    void (*MessageUnref)(void* message);
    unsigned int (*IterInit)(void* message, musicIter_t* iter);
    int (*IterType)(musicIter_t* iter);
    void (*IterRecurse)(musicIter_t* iter, musicIter_t* sub);
    void (*IterBasic)(musicIter_t* iter, void* value);
    unsigned int (*IterNext)(musicIter_t* iter);
} dbus;

static qboolean Music_Load(void) {
    if (!dbus.lib) {
        dbus.lib = Sys_LoadLibrary("libdbus-1.so.3");
        if (!dbus.lib) {
            return qfalse;
        }
        *(void**)&dbus.Get = Sys_LoadFunction(dbus.lib, "dbus_bus_get_private");
        *(void**)&dbus.ExitOnDisconnect = Sys_LoadFunction(dbus.lib, "dbus_connection_set_exit_on_disconnect");
        *(void**)&dbus.Close = Sys_LoadFunction(dbus.lib, "dbus_connection_close");
        *(void**)&dbus.Unref = Sys_LoadFunction(dbus.lib, "dbus_connection_unref");
        *(void**)&dbus.Call = Sys_LoadFunction(dbus.lib, "dbus_message_new_method_call");
        *(void**)&dbus.Append = Sys_LoadFunction(dbus.lib, "dbus_message_append_args");
        *(void**)&dbus.Send = Sys_LoadFunction(dbus.lib, "dbus_connection_send_with_reply_and_block");
        *(void**)&dbus.MessageUnref = Sys_LoadFunction(dbus.lib, "dbus_message_unref");
        *(void**)&dbus.IterInit = Sys_LoadFunction(dbus.lib, "dbus_message_iter_init");
        *(void**)&dbus.IterType = Sys_LoadFunction(dbus.lib, "dbus_message_iter_get_arg_type");
        *(void**)&dbus.IterRecurse = Sys_LoadFunction(dbus.lib, "dbus_message_iter_recurse");
        *(void**)&dbus.IterBasic = Sys_LoadFunction(dbus.lib, "dbus_message_iter_get_basic");
        *(void**)&dbus.IterNext = Sys_LoadFunction(dbus.lib, "dbus_message_iter_next");
    }
    return (qboolean)(dbus.Get && dbus.ExitOnDisconnect && dbus.Close && dbus.Unref && dbus.Call && dbus.Append &&
                      dbus.Send && dbus.MessageUnref && dbus.IterInit && dbus.IterType && dbus.IterRecurse &&
                      dbus.IterBasic && dbus.IterNext);
}

static qboolean Music_Order(void* bus, const char* player, const char* method) {
    void* message = dbus.Call(player, MUSIC_PATH, MUSIC_PLAYER, method);
    void* reply;

    if (!message) {
        return qfalse;
    }
    reply = dbus.Send(bus, message, 500, NULL);
    dbus.MessageUnref(message);
    if (!reply) {
        return qfalse;
    }
    dbus.MessageUnref(reply);
    return qtrue;
}

static void Music_Status(void* bus, const char* player, char* out, int size) {
    const char* interface = MUSIC_PLAYER;
    const char* property = "PlaybackStatus";
    const char* text = NULL;
    void* message = dbus.Call(player, MUSIC_PATH, "org.freedesktop.DBus.Properties", "Get");
    void* reply = NULL;
    musicIter_t iter, value;

    out[0] = '\0';
    if (!message) {
        return;
    }
    if (dbus.Append(message, MUSIC_STRING, &interface, MUSIC_STRING, &property, 0)) {
        reply = dbus.Send(bus, message, 500, NULL);
    }
    dbus.MessageUnref(message);
    if (!reply) {
        return;
    }
    if (dbus.IterInit(reply, &iter) && dbus.IterType(&iter) == MUSIC_VARIANT) {
        dbus.IterRecurse(&iter, &value);
        if (dbus.IterType(&value) == MUSIC_STRING) {
            dbus.IterBasic(&value, &text);
            Q_strncpyz(out, text, size);
        }
    }
    dbus.MessageUnref(reply);
}

static void Music_Apply(qboolean pause) {
    char status[32];
    void* bus;
    void* message;
    void* reply;
    musicIter_t iter, names;
    int i;

    if (!pause && !musicPausedCount) {
        return;
    }
    if (!Music_Load() || (bus = dbus.Get(0, NULL)) == NULL) {
        return;
    }
    dbus.ExitOnDisconnect(bus, 0);
    if (!pause) {
        for (i = 0; i < musicPausedCount; i++) {
            Music_Status(bus, musicPaused[i], status, sizeof(status));
            if (!strcmp(status, "Paused")) {
                Music_Order(bus, musicPaused[i], "Play");
            }
        }
        musicPausedCount = 0;
    } else {
        musicPausedCount = 0;
        reply = NULL;
        message = dbus.Call("org.freedesktop.DBus", "/org/freedesktop/DBus", "org.freedesktop.DBus", "ListNames");
        if (message) {
            reply = dbus.Send(bus, message, 500, NULL);
            dbus.MessageUnref(message);
        }
        if (reply) {
            if (dbus.IterInit(reply, &iter) && dbus.IterType(&iter) == MUSIC_ARRAY) {
                dbus.IterRecurse(&iter, &names);
                while (dbus.IterType(&names) == MUSIC_STRING && musicPausedCount < MUSIC_PLAYERS) {
                    const char* name = NULL;

                    dbus.IterBasic(&names, &name);
                    if (!strncmp(name, MUSIC_PREFIX, strlen(MUSIC_PREFIX)) && strlen(name) < MUSIC_NAME) {
                        Music_Status(bus, name, status, sizeof(status));
                        if (!strcmp(status, "Playing") && Music_Order(bus, name, "Pause")) {
                            Q_strncpyz(musicPaused[musicPausedCount++], name, MUSIC_NAME);
                        }
                    }
                    dbus.IterNext(&names);
                }
            }
            dbus.MessageUnref(reply);
        }
    }
    dbus.Close(bus);
    dbus.Unref(bus);
}

#else

static void Music_Apply(qboolean pause) {
    (void)pause;
}

#endif

static void Music_Thread(void* unused) {
    int wanted;

    (void)unused;
    while ((wanted = musicWanted) != musicDone) {
        Music_Apply((qboolean)wanted);
        musicDone = wanted;
    }
    musicBusy = 0;
}

static void Music_Start(void) {
    if (musicBusy || musicWanted == musicDone) {
        return;
    }
    musicBusy = 1;
    if (!Sys_ThreadCreate(Music_Thread, NULL)) {
        musicDone = musicWanted;
        musicBusy = 0;
    }
}

static qboolean CL_MusicPlaying(void) {
    const playerState_t* ps = &cl.snap.ps;
    const char* strings = cl.gameState.stringData;
    int gametype;

    if (clc.state != CA_ACTIVE || clc.demoplaying || !cl.snap.valid) {
        return qfalse;
    }
    if (ps->persistant[PERS_TEAM] == TEAM_SPECTATOR || ps->pm_type == PM_INTERMISSION || CL_WarmupTime()) {
        return qfalse;
    }
    gametype = atoi(Info_ValueForKey(strings + cl.gameState.stringOffsets[CS_SERVERINFO], "g_gametype"));
    if (gametype == GT_CA || gametype == GT_AD) {
        return (qboolean)(atoi(strings + cl.gameState.stringOffsets[CS_ROUND_TIME]) > 0 && ps->pm_type == PM_NORMAL &&
                          !(ps->pm_flags & PMF_FOLLOW) && ps->stats[STAT_HEALTH] > 0);
    }
    return qtrue;
}

void CL_MusicFrame(void) {
    musicWanted = cl_pauseMusic->integer && CL_MusicPlaying();
    Music_Start();
}

void CL_MusicInit(void) {
    cl_pauseMusic = Cvar_Get("cl_pauseMusic", "0", CVAR_ARCHIVE | CVAR_USERSAVE);
    Cvar_CheckRange(cl_pauseMusic, 0, 1, qtrue);
}

void CL_MusicShutdown(void) {
    int tries;

    musicWanted = 0;
    for (tries = 0; tries < 150 && (musicBusy || musicDone); tries++) {
        Music_Start();
        Sys_Sleep(10);
    }
}
