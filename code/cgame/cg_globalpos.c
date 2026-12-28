// Q3 team locations and stack order adapted from OSP2-BE cg_globalpos.c.
#include "cg_local.h"
#ifdef CGAME_Q3A

static vec3_t locations[MAX_LOCATIONS];
static qboolean known[MAX_LOCATIONS];

void CG_LoadTeamLocations(void) {
    // One row per QLM1 map, followed by repeated location ID and XYZ tuples.
    static char data[512 * 1024];
    char map[MAX_QPATH], *line, *next, *cursor;
    fileHandle_t file = 0;
    int length;

    memset(known, 0, sizeof(known));
    COM_StripExtension(COM_SkipPath(cgs.mapname), map, sizeof(map));
    length = trap_FS_FOpenFile("scripts/q3a_locations.txt", &file, FS_READ);
    if (!file) return;
    if (length <= 0 || length >= (int)sizeof(data)) {
        trap_FS_FCloseFile(file);
        return;
    }
    trap_FS_Read(data, length, file);
    trap_FS_FCloseFile(file);
    data[length] = 0;
    for (line = data; line; line = next) {
        next = strchr(line, '\n');
        if (next) *next++ = 0;
        cursor = strchr(line, '\t');
        if (!cursor) continue;
        *cursor++ = 0;
        if (Q_stricmp(map, line) && (Q_stricmpn(map, "map-", 4) || Q_stricmp(map + 4, line))) continue;
        while (*cursor) {
            int id, used;
            vec3_t point;
            if (sscanf(cursor, "%d %f %f %f%n", &id, &point[0], &point[1], &point[2], &used) != 4) break;
            if (id > 0 && id < MAX_LOCATIONS) {
                VectorCopy(point, locations[id]);
                known[id] = qtrue;
            }
            cursor += used;
        }
        return;
    }
}

int CG_TeamProxyOwner(const entityState_t* state) {
    if (state->eType == ET_PLAYER && state->number >= MAX_CLIENTS && state->otherEntityNum2 == 667 &&
        state->otherEntityNum >= 0 && state->otherEntityNum < MAX_CLIENTS)
        return state->otherEntityNum;
    return -1;
}

typedef struct {
    const float* origin;
    int rank;
    vec4_t color;
    qhandle_t shader;
} teamPoint_t;

void CG_AddGlobalPos(const qboolean present[MAX_CLIENTS]) {
    teamPoint_t points[MAX_CLIENTS] = {0};
    int i, j, team = CG_MarkerTeam(&cg.snap->ps);

    for (i = 0; i < cg.snap->numEntities; i++) {
        const entityState_t* es = &cg.snap->entities[i];
        int client = CG_TeamProxyOwner(es);
        if (client >= 0 && cg_entities[es->number].currentValid) {
            points[client].origin = cg_entities[es->number].lerpOrigin;
            points[client].rank = 2;
        }
    }
    for (i = 0; i < numSortedTeamPlayers; i++) {
        int client = sortedTeamPlayers[i];
        const q3aTeamInfo_t* info = &cgs.q3aTeamInfo[client];
        teamPoint_t* p = &points[client];
        if (!p->origin) {
            if (info->location <= 0 || info->location >= MAX_LOCATIONS || !known[info->location]) continue;
            p->origin = locations[info->location];
            p->rank = info->health > 0 ? 2 : 0;
        }
        if (cgs.q3aFreeze && (info->powerups & (1 << PW_BATTLESUIT))) p->rank = 1;
        if (cg_healthColorLevels.integer && info->health > 0)
            CG_GetColorForHealth(info->health, info->armor, p->color);
    }
    for (i = 0; i < MAX_CLIENTS; i++) {
        teamPoint_t* p = &points[i];
        if (!p->origin || present[i] || i == cg.snap->ps.clientNum ||
            !cgs.clientinfo[i].infoValid || cgs.clientinfo[i].team != team) continue;
        if (CG_Q3AFreezePlayerAlive(i) == 0) p->rank = 1;
        if (!p->rank && CG_HasTeamTaskSkull(i)) continue;
        p->shader = p->rank == 1 ? cgs.media.frozenShader :
                    p->rank == 2 ? cgs.media.friendShader : cgs.media.friendDeadShader;
        if (p->rank != 2 || !p->color[3]) Vector4Copy(colorWhite, p->color);
        p->color[3] = 0.66f;
    }
    for (i = 0; i < MAX_CLIENTS; i++) {
        teamPoint_t* p = &points[i];
        int index = 0, count = 0;
        if (!p->shader) continue;
        // Lowest first: dead, frozen, alive. Break ties by client number.
        for (j = 0; j < MAX_CLIENTS; j++) {
            if (!points[j].shader || !VectorCompare(p->origin, points[j].origin)) continue;
            count++;
            if (points[j].rank < p->rank || (points[j].rank == p->rank && j < i)) index++;
        }
        CG_AddTeamMarker(i, p->origin, p->shader, p->color, index, count, qtrue);
    }
}
#endif
