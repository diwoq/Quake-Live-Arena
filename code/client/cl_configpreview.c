// SPDX-License-Identifier: GPL-2.0-or-later
#include "client.h"

#define PREVIEW_SHOTS 5

typedef struct {
    char demo[MAX_OSPATH];
    char name[MAX_QPATH];
    int msec;
} previewShot_t;

static struct {
    previewShot_t shots[PREVIEW_SHOTS];
    int count, index, time;
    qboolean active, quit, started, capture;
} preview;

static struct {
    const char* name;
    char saved[MAX_CVAR_VALUE_STRING];
} overrides[] = {
    {"cg_drawDemoHUD"}, {"cg_specFov"}, {"cg_specCrosshair"}, {"cg_specItemTimers"},
    {"cg_specTeamVitals"}, {"cg_specDuelHealthArmor"}, {"cg_specNames"},
    {"cg_demoSkipPauses"}, {"cg_freecam"}, {"cg_thirdPerson"}, {"cl_freezeDemo"}
};

static qboolean PreviewName(const char* s) {
    return *s && strlen(s) < MAX_QPATH - 16 &&
           strspn(s, "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_-") == strlen(s);
}

static qboolean PreviewDemoName(const char* s) {
    return *s && strlen(s) < MAX_OSPATH - 8 && !strstr(s, "..") &&
           !strpbrk(s, "\";:\\\r\n") && s[0] != '/';
}

// Parse data only. Never execute commands in a scene file.
static qboolean PreviewParse(char* data) {
    char demo[MAX_OSPATH] = "";
    char* word;
    int i;
    while (*(word = COM_Parse(&data))) {
        previewShot_t* shot;
        if (!Q_stricmp(word, "previewDemo")) {
            word = COM_ParseExt(&data, qfalse);
            if (!PreviewDemoName(word)) return qfalse;
            Q_strncpyz(demo, word, sizeof(demo));
            continue;
        }
        if (Q_stricmp(word, "previewShot") || !*demo || preview.count == PREVIEW_SHOTS) return qfalse;
        shot = &preview.shots[preview.count];
        Q_strncpyz(shot->demo, demo, sizeof(shot->demo));
        word = COM_ParseExt(&data, qfalse);
        if (!*word || strlen(word) > 8 || strspn(word, "0123456789") != strlen(word)) return qfalse;
        shot->msec = atoi(word);
        word = COM_ParseExt(&data, qfalse);
        if (!PreviewName(word)) return qfalse;
        Q_strncpyz(shot->name, word, sizeof(shot->name));
        for (i = 0; i < preview.count; ++i) {
            if (!Q_stricmp(preview.shots[i].name, shot->name)) return qfalse;
        }
        preview.count++;
    }
    return preview.count > 0;
}

static void PreviewMark_f(void) {
    const char* set = Cmd_Argc() == 3 ? Cmd_Argv(2) : "standard";
    char line[MAX_OSPATH + MAX_QPATH + 64];
    fileHandle_t f;
    int len, written, i;
    void* data = NULL;
    if (preview.active || !clc.demoplaying || clc.state != CA_ACTIVE || !PreviewDemoName(clc.demoName)
        || Cmd_Argc() < 2 || Cmd_Argc() > 3 || !PreviewName(Cmd_Argv(1)) || !PreviewName(set)) {
        Com_Printf("During demo playback: previewMark <shot> [set]\n");
        return;
    }
    preview.count = 0;
    if (FS_ReadFile(va("previews/%s.cfg", set), &data) > 0) {
        if (!PreviewParse(data) || preview.count == PREVIEW_SHOTS) {
            FS_FreeFile(data);
            Com_Printf("previewMark: invalid or full set %s\n", set);
            return;
        }
    }
    if (data) FS_FreeFile(data);
    for (i = 0; i < preview.count; ++i) {
        if (!Q_stricmp(preview.shots[i].name, Cmd_Argv(1))) {
            Com_Printf("previewMark: duplicate shot %s\n", Cmd_Argv(1));
            return;
        }
    }
    Com_sprintf(line, sizeof(line), "\npreviewDemo \"%s\"\npreviewShot %d \"%s\"\n",
                clc.demoName, CL_DemoPos(), Cmd_Argv(1));
    f = FS_FOpenFileAppend(va("previews/%s.cfg", set));
    if (!f) {
        Com_Printf("previewMark: cannot open previews/%s.cfg\n", set);
        return;
    }
    len = (int)strlen(line);
    written = FS_Write(line, len, f);
    FS_FCloseFile(f);
    if (written == len) Com_Printf("previews/%s.cfg: %s", set, line);
    else Com_Printf("previewMark: write failed\n");
}

qboolean CL_PreviewActive(void) {
    return preview.active;
}

static void PreviewFinish(const char* result) {
    int i;
    preview.active = qfalse;
    for (i = 0; i < ARRAY_LEN(overrides); ++i) {
        Cvar_Set(overrides[i].name, overrides[i].saved);
    }
    Com_Printf("configPreview: %s (%d/%d)\n", result, preview.index, preview.count);
    if (preview.quit) Cbuf_AddText("quit\n");
}

void CL_PreviewDisconnect(void) {
    if (preview.active) PreviewFinish("interrupted or demo ended before target");
}

static void PreviewOpen(void) {
    int i;
    preview.started = qfalse;
    preview.active = qfalse;
    if (!CL_OpenDemo(preview.shots[preview.index].demo) || !clc.demoplaying) {
        Com_Printf("configPreview: %s\n", preview.shots[preview.index].demo);
        PreviewFinish("could not start demo");
        return;
    }
    preview.active = qtrue;
    for (i = 0; i < ARRAY_LEN(overrides); ++i) Cvar_Set(overrides[i].name, "0");
}

static void ConfigPreview_f(void) {
    int i;
    void* data = NULL;
    qboolean valid;
    if (preview.active || CL_BenchmarkActive() || cl_timedemo->integer || CL_VideoRecording()
        || (clc.state != CA_DISCONNECTED && !clc.demoplaying)) {
        Com_Printf("configPreview: stop the current session first\n");
        return;
    }
    if ((Cmd_Argc() != 2 && Cmd_Argc() != 3) || !PreviewName(Cmd_Argv(1))
        || (Cmd_Argc() == 3 && Q_stricmp(Cmd_Argv(2), "quit"))) {
        Com_Printf("usage: configPreview <set> [quit]\n");
        return;
    }
    memset(&preview, 0, sizeof(preview));
    preview.quit = Cmd_Argc() == 3;
    FS_ReadFile(va("previews/%s.cfg", Cmd_Argv(1)), &data);
    valid = data && PreviewParse(data);
    if (data) FS_FreeFile(data);
    if (!valid) {
        Com_Printf("configPreview: invalid or missing previews/%s.cfg (1-5 unique shots)\n", Cmd_Argv(1));
        if (preview.quit) Cbuf_AddText("quit\n");
        return;
    }
    for (i = 0; i < ARRAY_LEN(overrides); ++i) {
        Cvar_VariableStringBuffer(overrides[i].name, overrides[i].saved, sizeof(overrides[i].saved));
    }
    PreviewOpen();
}

// Drive demo time independently of wall time, preserving events between marks.
void CL_PreviewTime(void) {
    int remaining;
    if (!preview.started) {
        preview.time = clc.timeDemoBaseTime;
        preview.started = qtrue;
    } else {
        remaining = preview.shots[preview.index].msec - CL_DemoPos();
        if (remaining > 0) preview.time += remaining > 10 ? 10 : remaining;
    }
    cl.oldServerTime = cl.serverTime = preview.time;
    cl.serverTimeDelta = cl.serverTime - cls.realtime;
    cl.serverTimeFraction = 0;
}

void CL_PreviewBeforeScreen(void) {
    previewShot_t* shot;
    if (!preview.active || clc.state != CA_ACTIVE || !preview.started) return;
    shot = &preview.shots[preview.index];
    if (CL_DemoPos() > shot->msec) {
        PreviewFinish("target missed");
    } else if (CL_DemoPos() == shot->msec) {
        // A previous run's output must never count as a successful capture.
        if (FS_FileExists("screenshots/config-preview/.capture.png")) {
            PreviewFinish("unfinished .capture.png in output directory");
            return;
        }
        Cbuf_ExecuteText(EXEC_NOW, "screenshotncPNG config-preview/.capture\n");
        preview.capture = qtrue;
    }
}

void CL_PreviewAfterScreen(void) {
    previewShot_t* shot;
    char path[MAX_OSPATH];
    const char* temp = "screenshots/config-preview/.capture.png";
    if (!preview.active || !preview.capture) return;
    preview.capture = qfalse;
    shot = &preview.shots[preview.index];
    if (!FS_FileExists(temp)) {
        PreviewFinish("screenshot failed");
        return;
    }
    Com_sprintf(path, sizeof(path), "screenshots/config-preview/%s.png", shot->name);
    if (FS_FileExists(path)) FS_HomeRemove(path);
    FS_Rename(temp, path);
    if (FS_FileExists(temp) || !FS_FileExists(path)) {
        PreviewFinish("cannot save screenshot");
        return;
    }
    Com_Printf("configPreview: %s %s pos=%d serverTime=%d\n", shot->demo, shot->name, CL_DemoPos(), cl.serverTime);
    if (++preview.index == preview.count) {
        PreviewFinish("complete");
        CL_Disconnect(qtrue);
    } else if (strcmp(shot->demo, preview.shots[preview.index].demo)
               || preview.shots[preview.index].msec <= shot->msec) {
        PreviewOpen();
    }
}

void CL_PreviewInit(void) {
    Cmd_AddCommand("configPreview", ConfigPreview_f);
    Cmd_AddCommand("previewMark", PreviewMark_f);
}

void CL_PreviewShutdown(void) {
    Cmd_RemoveCommand("configPreview");
    Cmd_RemoveCommand("previewMark");
}
