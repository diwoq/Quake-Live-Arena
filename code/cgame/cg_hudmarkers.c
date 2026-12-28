// Teammate border markers adapted from OSP2-BE's CG_HudBorderMarker.
#include "cg_local.h"

void CG_AddTeamMarker(int client, const vec3_t origin, qhandle_t shader, const vec4_t color,
                      int index, int count, qboolean approximate) {
    const float depth = 8.0f;
    vec3_t delta;
    float front, left, up, halfX, halfY, unit, size, limit, step, ratio;
    refEntity_t ent = {0};

    if (!shader) {
        return;
    }
    VectorSubtract(origin, cg.refdef.vieworg, delta);
    delta[2] += 48;
    front = DotProduct(delta, cg.refdef.viewaxis[0]);
    left = DotProduct(delta, cg.refdef.viewaxis[1]);
    up = DotProduct(delta, cg.refdef.viewaxis[2]);
    halfX = depth * tan(cg.refdef.fov_x * M_PI / 360.0);
    halfY = depth * tan(cg.refdef.fov_y * M_PI / 360.0);
    if (front > 0 && fabs(left) * depth <= front * halfX && fabs(up) * depth <= front * halfY) {
        // Real entities already have an overhead sprite or name.
        if (approximate && cg_teammatePOIs.integer && cg_drawSprites.integer) {
            floatingEffect_t* fx = CG_AllocFloatingEffect();
            if (fx) {
                fx->type = FE_FLOAT_SPRITE;
                fx->clientNum = client;
                fx->shader = shader;
                fx->zOffset = 48;
                fx->worldSize = cg_teammatePOIsMaxWidth.value;
                fx->minPixels = cg_teammatePOIsMinWidth.value;
                fx->stacks = index;
                fx->markerGroupSize = count;
                VectorCopy(origin, fx->origin);
                Vector4Copy(color, fx->color);
            }
        }
        return;
    }
    if (!cg_drawHudMarkers.integer || halfX <= 0 || halfY <= 0) {
        return;
    }

    // Work on a plane in front of the camera so the sprite can rotate like OSP's arrow.
    unit = halfY / 240.0f;
    size = cg_hudMarkerMaxSize.value * 150.0f * depth / (halfX * MAX(1.0f, VectorLength(delta)));
    size = Com_Clamp(MIN(cg_hudMarkerMinSize.value, cg_hudMarkerMaxSize.value), cg_hudMarkerMaxSize.value, size);
    ent.radius = MIN(size * unit * 0.5f, MIN(halfX, halfY / count) * 0.95f);
    if (fabs(left) + fabs(up) < 0.001f) {
        up = -1;
    }
    ent.rotation = atan2(-up, left) * 180.0f / M_PI + 270;
    halfX -= ent.radius;
    halfY -= ent.radius;
    ratio = MAX(fabs(left) / halfX, fabs(up) / halfY);
    left /= ratio;
    up /= ratio;
    step = MIN(ent.radius * 2.2f, 2 * halfY / MAX(1, count - 1));
    limit = halfY - (count - 1) * step;
    up = MIN(up, limit) + index * step;
    VectorMA(cg.refdef.vieworg, depth, cg.refdef.viewaxis[0], ent.origin);
    VectorMA(ent.origin, left, cg.refdef.viewaxis[1], ent.origin);
    VectorMA(ent.origin, up, cg.refdef.viewaxis[2], ent.origin);
    ent.reType = RT_SPRITE;
    ent.renderfx = RF_FIRST_PERSON | RF_DEPTHHACK;
    ent.customShader = shader;
    ent.shaderRGBA[0] = color[0] * 255;
    ent.shaderRGBA[1] = color[1] * 255;
    ent.shaderRGBA[2] = color[2] * 255;
    ent.shaderRGBA[3] = color[3] * 168;
    trap_R_AddRefEntityToScene(&ent);
}

void CG_AddHudMarkers(void) {
    int i, team = CG_MarkerTeam(&cg.snap->ps);
    qboolean present[MAX_CLIENTS] = {qfalse};

    qboolean needed = cg_drawHudMarkers.integer != 0;
#ifdef CGAME_Q3A
    // GlobalPos also supplies on-screen POIs when border markers are disabled.
    needed = needed || (cg_teammatePOIs.integer && cg_drawSprites.integer);
#endif
    if (!needed || !cg_draw2D.integer ||
        cgs.gametype < GT_TEAM || (team != TEAM_RED && team != TEAM_BLUE) ||
        cg.snap->ps.pm_type == PM_INTERMISSION || CG_SplitActive()) {
        return;
    }
    for (i = 0; i < cg.snap->numEntities; i++) {
        const entityState_t* es = &cg.snap->entities[i];
        centity_t* cent = &cg_entities[es->number];
        int client = es->clientNum;
        qboolean frozen = cgs.gametype == GT_FREEZE && (es->powerups & (1 << PW_FREEZE));
        vec4_t color = {1, 1, 1, 1};
        qhandle_t shader;

        if (es->eType != ET_PLAYER || !cent->currentValid || (es->eFlags & EF_NODRAW)) continue;
#ifdef CGAME_Q3A
        if (es->number >= MAX_CLIENTS) {
            client = CG_Q3AFrozenBodyOwner(es);
            frozen = qtrue;
        }
#endif
        if (client < 0 || client >= MAX_CLIENTS || (!frozen && (es->eFlags & EF_DEAD)) ||
            client == cg.snap->ps.clientNum || !cgs.clientinfo[client].infoValid ||
            cgs.clientinfo[client].team != team || present[client]) continue;
        present[client] = qtrue;
        if (!cg_drawHudMarkers.integer) continue;
        shader = frozen ? cgs.media.frozenShader : cgs.media.friendShader;
        if (!frozen) {
            int health, armor;
            if ((es->powerups & ((1 << PW_REDFLAG) | (1 << PW_BLUEFLAG))) && cgs.media.flagCarrierShader)
                shader = cgs.media.flagCarrierShader;
            else if (cg.time - cent->pe.lastPainTime < cg_drawHitFriendTime.integer)
                shader = cgs.media.friendHitShader;
            if (cg_healthColorLevels.integer && CG_ReadTeamVitals(client, &health, &armor) && health > 0)
                CG_GetColorForHealth(health, armor, color);
        }
        CG_AddTeamMarker(client, cent->lerpOrigin, shader, color, 0, 1, qfalse);
    }
#ifdef CGAME_Q3A
    CG_AddGlobalPos(present);
#endif
}
