#include "cg_local.h"
#include "../ui/ui_shared.h"
#include "../qcommon/q_emoji.h"

static emojiSet_t emojis;
static int listPage;
static unsigned listStart;

void CG_InitEmojis(void) {
    char config[16384];
    fileHandle_t file;
    int len = trap_FS_FOpenFile(EMOJI_CONFIG, &file, FS_READ);
    listPage = 0;
    config[0] = '\0';
    if (file) {
        if (len > 0 && len < (int)sizeof(config)) {
            trap_FS_Read(config, len, file);
            config[len] = '\0';
        }
        trap_FS_FCloseFile(file);
    }
    Q_LoadEmojis(&emojis, config, trap_R_RegisterShaderNoMip);
    if (!emojis.count) CG_Printf("No chat emoji loaded from " EMOJI_CONFIG "\n");
}

// Use exactly the same runs for measuring and painting. Carry the last color
// code across pictures without tinting the picture itself.
static float ChatRuns(const char* text, const char* body, float x, float y, float scale,
                      float* color, int style) {
    char run[CHAT_LINE_TEXT + 10];
    const char* p = text;
    float start = x, sx = 1, sy = 1;
    float height = CG_DrawTextCapHeight(scale, 1);
    float size = height * 1.25f;
    int n = 0, carry = 0, length = 0;
    CG_AdjustFrom640(NULL, NULL, &sx, &sy);
    while (1) {
        const chatEmoji_t* item = p >= body && *p == ':' ? Q_FindEmoji(&emojis, p) : NULL;
        if (*p && !item) {
            int bytes = 0;
            if (*p == '^') {
                if (cgs.q3aPhysics.osp) bytes = Q_OSPColorToken(p, NULL);
                else if (Q_IsColorString(p)) bytes = 2;
            }
            if (bytes) {
                carry = n;
                length = bytes;
            } else bytes = 1;
            memcpy(run + n, p, bytes);
            n += bytes;
            p += bytes;
            continue;
        }
        if (n) {
            run[n] = '\0';
            if (color) CG_DrawText(x, y, 1, scale, color, run, 0, 0, style);
            // Text bounds stop at the last inked pixel. A trailing probe
            // includes the advance of spaces immediately before an image.
            if (item && run[n - 1] == ' ') {
                run[n] = 'H';
                run[n + 1] = '\0';
                x += CG_DrawTextWidth(run, scale, 0, 1) - CG_DrawTextWidth("H", scale, 0, 1);
            } else {
                x += CG_DrawTextWidth(run, scale, 0, 1);
            }
            memmove(run, run + carry, length);
            n = length;
            carry = 0;
        }
        if (!item) break;
        if (color) {
            vec4_t tint = {1, 1, 1, color[3]};
            float top = y - (height + size) * 0.5f;
            float w = size * sy / sx;
            if (style == ITEM_TEXTSTYLE_SHADOWED || style == ITEM_TEXTSTYLE_SHADOWEDMORE) {
                vec4_t shadow = {0, 0, 0, color[3]};
                float offset = style == ITEM_TEXTSTYLE_SHADOWED ? 1 : 2;
                trap_R_SetColor(shadow);
                CG_DrawPic(x + offset, top + offset, w, size, item->shader);
            }
            trap_R_SetColor(tint);
            CG_DrawPic(x, top, w, size, item->shader);
            trap_R_SetColor(NULL);
        }
        x += size * sy / sx;
        p += item->length;
    }
    return x - start;
}

qboolean CG_DrawEmojiChat(const chatLine_t* line, float x, float y, float scale, vec4_t color, int style) {
    const char* body = Q_EmojiBody(line->text, line->sender);
    const char* p = body;
    float room, width;
    while ((p = strchr(p, ':')) != NULL && !Q_FindEmoji(&emojis, p)) p++;
    if (!p) return qfalse;
    room = MAX(640.0f, 480.0f * cgs.glconfig.vidWidth / cgs.glconfig.vidHeight) - x;
    width = ChatRuns(line->text, body, 0, 0, scale, NULL, style);
    if (room > 0 && width > room) scale *= room / width;
    ChatRuns(line->text, body, x, y, scale, color, style);
    return qtrue;
}

#define LIST_ROWS 14
#define LIST_COLUMNS 4
#define LIST_SIZE (LIST_ROWS * LIST_COLUMNS)
#define LIST_TIMEOUT 120000

void CG_EmojiList_f(void) {
    int page = trap_Argc() > 1 ? atoi(CG_Argv(1)) : 1;
    int pages = (emojis.count + LIST_SIZE - 1) / LIST_SIZE;
    if (!cg_drawEmojis.integer || !pages) {
        CG_Printf("Chat emoji disabled or unavailable.\n");
        return;
    }
    page = MAX(1, MIN(page, pages));
    if (listPage && (trap_Argc() == 1 || page == listPage)) {
        listPage = 0;
        return;
    }
    listPage = page;
    listStart = trap_Milliseconds();
}

void CG_DrawEmojiList(void) {
    vec4_t bg = {0, 0, 0.04f, 0.88f};
    unsigned elapsed;
    int first, i;
    float sx = 1, sy = 1;
    if (!listPage) return;
    elapsed = (unsigned)trap_Milliseconds() - listStart;
    if (elapsed >= LIST_TIMEOUT || !cg_drawEmojis.integer) {
        listPage = 0;
        return;
    }
    first = (listPage - 1) * LIST_SIZE;
    CG_AdjustFrom640(NULL, NULL, &sx, &sy);
    CG_FillRect(18, 30, 604, 420, bg);
    CG_DrawText(32, 54, 1, 0.30f, colorWhite, va("Emoji    ^2%d^7 / %d", listPage,
                (emojis.count + LIST_SIZE - 1) / LIST_SIZE), 0, 0, 0);
    for (i = 0; i < LIST_SIZE && first + i < emojis.count; i++) {
        const chatEmoji_t* item = &emojis.entries[first + i];
        float x = 32 + (i / LIST_ROWS) * 146;
        float y = 66 + (i % LIST_ROWS) * 24;
        float scale = 0.24f;
        const char* label = va(":%s:", item->name);
        int width = CG_DrawTextWidth(label, scale, 0, 1);
        if (width > 115) scale *= 115.0f / width;
        trap_R_SetColor(NULL);
        CG_DrawPic(x, y, 19 * sy / sx, 19, item->shader);
        CG_DrawText(x + 24, y + 14, 1, scale, colorWhite, label, 0, 0, 0);
    }
    CG_DrawText(32, 432, 1, 0.24f, colorWhite,
                va("^3/emojilist <page>^7    /emojilist to close    %ds", (LIST_TIMEOUT - elapsed + 999) / 1000), 0, 0, 0);
}
