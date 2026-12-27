// Shared by the HUD preview and cgame. Layout units are relative to the top left.
typedef struct {
    float x, y, zoom;
} wsPanel_t;

static void WS_Fill(const wsPanel_t* p, float x, float y, float w, float h, const vec4_t color) {
    WS_DrawRect(p->x + x * p->zoom, p->y + y * p->zoom, w * p->zoom, h * p->zoom, color);
}

static void WS_Pic(const wsPanel_t* p, float x, float y, float w, float h, qhandle_t icon) {
    WS_DrawPic(p->x + x * p->zoom, p->y + y * p->zoom, w * p->zoom, h * p->zoom, icon);
}

static void WS_Cell(const wsPanel_t* p, float center, float baseline, float width, float scale,
                    const vec4_t color, const char* text) {
    float size;

    scale *= p->zoom;
    width *= p->zoom;
    size = WS_TextWidth(text, scale, 0);
    if (size > width) {
        scale *= width / size;
        size = WS_TextWidth(text, scale, 0);
    }
    WS_DrawText(p->x + center * p->zoom - size * 0.5f, p->y + baseline * p->zoom, 0, scale, color, text, 0, 0);
}

static void WS_Item(const wsPanel_t* panel, float x, float y, const char* icon, int count) {
    WS_Pic(panel, x, y + 3, 10, 10, WS_Register(icon));
    WS_Cell(panel, x + 21, y + 11, 20, 0.16f, colorWhite, va("%d", count));
}

typedef struct {
    qhandle_t icon;
    qboolean melee;
    int hits, atts, accuracy, kills, deaths, pickups, drops;
} wsRow_t;

typedef struct {
    const char* label;
    int value;
    const float* color;
    enum { WSTAT_NUMBER, WSTAT_TIME } format;
} wsCell_t;

typedef struct {
    const char* name;
    const float* accent;
    int kills, deaths, damageGiven, damageReceived;
    int healthTaken, megaHealth, armorTaken, greenArmor, yellowArmor, redArmor;
    int score;
    wsCell_t secondary;
} wsPlayer_t;

static const vec4_t wsYellow = {1, 0.86f, 0.38f, 1};
static const vec4_t wsGreen = {0.56f, 0.93f, 0.50f, 1};
static const vec4_t wsRed = {1, 0.48f, 0.44f, 1};
static const vec4_t wsMuted = {0.76f, 0.78f, 0.82f, 1};

enum { WS_HEADER_HEIGHT = 21, WS_SUMMARY_HEIGHT = 18 };

static float WS_Height(int count, qboolean items) {
    return WS_HEADER_HEIGHT + WS_SUMMARY_HEIGHT + (count ? 12 + count * 11 : 0) + (items ? 16 : 0);
}

static void WS_Pair(const wsPanel_t* panel, float center, float baseline, float width,
                    const char* label, const vec4_t color, const char* value) {
    const float labelWidth = WS_TextWidth(label, 0.13f, 0);
    const float valueWidth = WS_TextWidth(value, 0.17f, 0);
    const float available = width - 3;
    const float total = labelWidth + valueWidth;
    const float scale = total > available ? available / total : 1;
    WS_Cell(panel, center - (valueWidth * scale + 3) / 2, baseline, labelWidth * scale,
            0.13f, color, label);
    WS_Cell(panel, center + (labelWidth * scale + 3) / 2, baseline, valueWidth * scale,
            0.17f, colorWhite, value);
}

static void WS_Draw(const wsPanel_t* panel, const wsPlayer_t* stats, const wsCell_t* cells, int numCells,
                    const wsRow_t* rows, int count, qboolean items, qboolean hidden, const char* message) {
    static const vec4_t background = {0.025f, 0.03f, 0.04f, 0.88f};
    static const vec4_t stripe = {1, 1, 1, 0.05f};
    static const vec4_t band = {1, 1, 1, 0.10f};
    static const char* labels[] = {"Acc", "Hits / Atts", "Kills", "Dths", "PkUp", "Drop"};
    static const float columns[] = {39, 90, 141, 176, 211, 246};
    const float* colors[] = {wsYellow, wsMuted, wsGreen, wsRed, wsGreen, wsRed};
    const float width = WSTATS_WIDTH, rowHeight = 11;
    const float height = WS_Height(count, items);
    const float deaths = stats->deaths;
    const float x = 0;
    float y = 0;
    int i;

    if (message) {
        WS_Fill(panel, x, y, width, 16, background);
        WS_Cell(panel, x + width / 2, y + 11, width - 8, 0.16f, wsMuted, message);
        return;
    }
    WS_Fill(panel, x, y, width, height, background);
    WS_Fill(panel, x, y, width, 1, stats->accent);
    {
        const float nameWidth = stats->secondary.label ? 58 : 96;
        WS_Cell(panel, x + nameWidth / 2, y + 14, nameWidth - 5, 0.19f, colorWhite, stats->name);
        WS_Cell(panel, x + nameWidth + 12, y + 14, 23, 0.13f, wsYellow, "SCORE");
        WS_Cell(panel, x + nameWidth + 36, y + 15, 22, 0.23f, wsYellow, va("%d", stats->score));
        if (stats->secondary.label) {
            WS_Pair(panel, x + 125, y + 14, 36, stats->secondary.label, stats->secondary.color,
                    va("%d", stats->secondary.value));
        }
    }
    WS_Fill(panel, x + 145, y + 5, 1, 11, band);
    WS_Cell(panel, x + 157, y + 14, 20, 0.13f, wsMuted, "DMG");
    WS_Cell(panel, x + 181, y + 14, 25, 0.16f, wsGreen, hidden ? "XX" : va("%d", stats->damageGiven));
    WS_Cell(panel, x + 196, y + 14, 5, 0.15f, wsMuted, "/");
    WS_Cell(panel, x + 211, y + 14, 25, 0.16f, wsRed, hidden ? "XX" : va("%d", stats->damageReceived));
    WS_Cell(panel, x + 232, y + 14, 13, 0.13f, wsMuted, "DR");
    WS_Cell(panel, x + 249, y + 14, 20, 0.16f, colorWhite, hidden ? "XX" :
                  va("%.2f", (float)stats->damageGiven / (stats->damageReceived > 0 ? stats->damageReceived : 1)));
    y += WS_HEADER_HEIGHT;
    {
        int n = 0;
        float step;
        for (i = 0; i < numCells; i++) {
            if (cells[i].label) n++;
        }
        step = width / (n + 1); // Reserve the last column for K/D.
        WS_Fill(panel, x, y, width, WS_SUMMARY_HEIGHT, stripe);
        n = 0;
        for (i = 0; i < numCells; i++) {
            const char* label = cells[i].label;
            const int value = cells[i].value;
            const char* text;
            float center;
            if (!label) continue;
            center = x + (n++ + 0.5f) * step;
            if (cells[i].format == WSTAT_TIME) {
                text = va("%d:%02d", value / 60, value % 60);
            } else {
                text = va("%d", value);
            }
            WS_Pair(panel, center, y + 12, step - 2, label, cells[i].color, text);
        }
        WS_Pair(panel, x + width - step / 2, y + 12, step - 2, "K/D", wsMuted,
                va("%.2f", stats->kills / (deaths > 0 ? deaths : 1)));
        y += WS_SUMMARY_HEIGHT;
    }
    if (count) {
        WS_Fill(panel, x, y, width, 12, band);
        for (i = 0; i < ARRAY_LEN(labels); i++) {
            WS_Cell(panel, x + columns[i], y + 9, i == 1 ? 60 : 32, 0.14f, colors[i], labels[i]);
        }
        y += 12;
    }
    for (i = 0; i < count; i++, y += rowHeight) {
        const wsRow_t* w = &rows[i];
        const int values[] = {w->kills, w->deaths, w->pickups, w->drops};
        int j;

        if (i & 1) {
            WS_Fill(panel, x, y, width, rowHeight, stripe);
        }
        WS_Pic(panel, x + 6, y, rowHeight, rowHeight, w->icon);
        WS_Cell(panel, x + columns[0], y + 8.5f, 32, 0.16f, wsYellow,
                      !w->melee && w->atts ? va("%d%%", w->accuracy) : "-");
        WS_Cell(panel, x + columns[1] - 16, y + 8.5f, 26, 0.16f, colorWhite, va("%d", w->hits));
        WS_Cell(panel, x + columns[1], y + 8.5f, 5, 0.15f, wsMuted, "/");
        WS_Cell(panel, x + columns[1] + 16, y + 8.5f, 26, 0.16f, wsMuted,
                      w->melee ? "-" : va("%d", w->atts));
        for (j = 0; j < ARRAY_LEN(values); j++) {
            WS_Cell(panel, x + columns[j + 2], y + 8.5f, 32, 0.16f, colors[j + 2], va("%d", values[j]));
        }
    }
    if (items) {
        WS_Fill(panel, x, y, width, 16, band);
        WS_Cell(panel, x + 12, y + 11, 16, 0.13f, wsMuted, "HP");
        WS_Cell(panel, x + 35, y + 11, 28, 0.16f, colorWhite, va("%d", stats->healthTaken));
        WS_Item(panel, x + 55, y, "icons/iconh_mega", stats->megaHealth);
        WS_Fill(panel, x + 92, y + 3, 1, 10, band);
        WS_Cell(panel, x + 112, y + 11, 32, 0.13f, wsMuted, "ARMOR");
        WS_Cell(panel, x + 144, y + 11, 28, 0.16f, colorWhite, va("%d", stats->armorTaken));
        WS_Item(panel, x + 162, y, "icons/iconr_green", stats->greenArmor);
        WS_Item(panel, x + 196, y, "icons/iconr_yellow", stats->yellowArmor);
        WS_Item(panel, x + 230, y, "icons/iconr_red", stats->redArmor);
    }
}

static void WS_Preview(float x, float y, float scale) {
    static const char* icons[] = {
        "icons/iconw_gauntlet", "icons/iconw_machinegun", "icons/iconw_shotgun",
        "icons/iconw_grenade", "icons/iconw_rocket", "icons/iconw_lightning",
        "icons/iconw_railgun", "icons/iconw_plasma", "icons/iconw_bfg"
    };
    const wsPanel_t panel = {x, y, scale > 0 ? scale / WSTATS_SCALE : 1};
    static const vec4_t cyan = {0.40f, 0.90f, 1, 1};
    const wsPlayer_t player = {"Visor", wsGreen, 18, 9, 2410, 1620, 450, 2, 575, 1, 5, 3,
                               25, {"Wins", 5, wsMuted}};
    const wsCell_t cells[] = {
        {"Kills", 18, wsGreen}, {"Thaws", 7, cyan}, {"Dths", 8, wsRed},
        {"Sui", 1, wsRed}
    };
    wsRow_t rows[ARRAY_LEN(icons)];
    int i;

    for (i = 0; i < ARRAY_LEN(icons); i++) {
        wsRow_t row = {WS_Register(icons[i]), i == 0, 2 + i * 3, 50, 4 + i * 6, i % 3 + 1, i != 0, 4, 1};
        rows[i] = row;
    }
    WS_Draw(&panel, &player, cells, ARRAY_LEN(cells), rows, ARRAY_LEN(rows), qtrue, qfalse, NULL);
}

#undef WS_DrawRect
#undef WS_DrawPic
#undef WS_DrawText
#undef WS_TextWidth
#undef WS_Register
