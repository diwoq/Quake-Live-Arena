#include "tr_fontstash.h"

#include <string.h>

#define RTL_MAX_CHARS 1024

enum { JOIN_NONE, JOIN_RIGHT, JOIN_DUAL, JOIN_CAUSING, JOIN_MARK };

typedef struct {
    unsigned int cp;
    char color;
} rtlChar_t;

typedef struct {
    unsigned short cp;
    unsigned short isolated;
    unsigned char join;
} rtlForm_t;

static const rtlForm_t rtlForms[] = {
    {0x0621, 0xfe80, JOIN_NONE}, {0x0622, 0xfe81, JOIN_RIGHT}, {0x0623, 0xfe83, JOIN_RIGHT}, {0x0624, 0xfe85, JOIN_RIGHT},
    {0x0625, 0xfe87, JOIN_RIGHT}, {0x0626, 0xfe89, JOIN_DUAL}, {0x0627, 0xfe8d, JOIN_RIGHT}, {0x0628, 0xfe8f, JOIN_DUAL},
    {0x0629, 0xfe93, JOIN_RIGHT}, {0x062a, 0xfe95, JOIN_DUAL}, {0x062b, 0xfe99, JOIN_DUAL}, {0x062c, 0xfe9d, JOIN_DUAL},
    {0x062d, 0xfea1, JOIN_DUAL}, {0x062e, 0xfea5, JOIN_DUAL}, {0x062f, 0xfea9, JOIN_RIGHT}, {0x0630, 0xfeab, JOIN_RIGHT},
    {0x0631, 0xfead, JOIN_RIGHT}, {0x0632, 0xfeaf, JOIN_RIGHT}, {0x0633, 0xfeb1, JOIN_DUAL}, {0x0634, 0xfeb5, JOIN_DUAL},
    {0x0635, 0xfeb9, JOIN_DUAL}, {0x0636, 0xfebd, JOIN_DUAL}, {0x0637, 0xfec1, JOIN_DUAL}, {0x0638, 0xfec5, JOIN_DUAL},
    {0x0639, 0xfec9, JOIN_DUAL}, {0x063a, 0xfecd, JOIN_DUAL}, {0x0641, 0xfed1, JOIN_DUAL}, {0x0642, 0xfed5, JOIN_DUAL},
    {0x0643, 0xfed9, JOIN_DUAL}, {0x0644, 0xfedd, JOIN_DUAL}, {0x0645, 0xfee1, JOIN_DUAL}, {0x0646, 0xfee5, JOIN_DUAL},
    {0x0647, 0xfee9, JOIN_DUAL}, {0x0648, 0xfeed, JOIN_RIGHT}, {0x0649, 0xfeef, JOIN_RIGHT}, {0x064a, 0xfef1, JOIN_DUAL},
    {0x0679, 0xfb66, JOIN_DUAL}, {0x067e, 0xfb56, JOIN_DUAL}, {0x0686, 0xfb7a, JOIN_DUAL}, {0x0688, 0xfb88, JOIN_RIGHT},
    {0x0691, 0xfb8c, JOIN_RIGHT}, {0x0698, 0xfb8a, JOIN_RIGHT}, {0x06a9, 0xfb8e, JOIN_DUAL}, {0x06af, 0xfb92, JOIN_DUAL},
    {0x06ba, 0xfb9e, JOIN_RIGHT}, {0x06be, 0xfbaa, JOIN_DUAL}, {0x06c1, 0xfba6, JOIN_DUAL}, {0x06cc, 0xfbfc, JOIN_DUAL},
    {0x06d2, 0xfbae, JOIN_RIGHT},
};

static const rtlForm_t* RTL_Form(unsigned int cp) {
    int i;

    for (i = 0; i < (int)(sizeof(rtlForms) / sizeof(rtlForms[0])); i++) {
        if (rtlForms[i].cp == cp)
            return &rtlForms[i];
    }
    return NULL;
}

static int RTL_IsMark(unsigned int cp) {
    return (cp >= 0x0591 && cp <= 0x05bd) || cp == 0x05bf || cp == 0x05c1 || cp == 0x05c2 || cp == 0x05c4 ||
           cp == 0x05c5 || cp == 0x05c7 || (cp >= 0x0610 && cp <= 0x061a) || (cp >= 0x064b && cp <= 0x065f) ||
           cp == 0x0670 || (cp >= 0x06d6 && cp <= 0x06dc) || (cp >= 0x06df && cp <= 0x06e4) ||
           (cp >= 0x06e7 && cp <= 0x06e8) || (cp >= 0x06ea && cp <= 0x06ed);
}

static int RTL_IsDigit(unsigned int cp) {
    return (cp >= '0' && cp <= '9') || (cp >= 0x0660 && cp <= 0x0669) || (cp >= 0x06f0 && cp <= 0x06f9);
}

static int RTL_IsStrong(unsigned int cp) {
    return cp >= 0x0590 && cp <= 0x077f && !RTL_IsDigit(cp) && !RTL_IsMark(cp);
}

static int RTL_IsNeutral(unsigned int cp) {
    if (cp == '^')
        return 0;
    if (cp < 0x80)
        return !((cp >= 'a' && cp <= 'z') || (cp >= 'A' && cp <= 'Z'));
    return cp == 0xa0 || cp == 0xab || cp == 0xbb || RTL_IsMark(cp) || RTL_IsDigit(cp);
}

static int RTL_Join(const rtlChar_t* c) {
    const rtlForm_t* form;

    if (RTL_IsMark(c->cp))
        return JOIN_MARK;
    if (c->cp == 0x0640)
        return JOIN_CAUSING;
    form = RTL_Form(c->cp);
    return form ? form->join : JOIN_NONE;
}

static int RTL_Shape(const rtlChar_t* in, int count, rtlChar_t* out) {
    int i, j, n = 0, before = JOIN_NONE;

    for (i = 0; i < count; i++) {
        const rtlForm_t* form = RTL_Form(in[i].cp);
        int join = RTL_Join(&in[i]), after = JOIN_NONE, joinsBefore, joinsAfter;

        out[n] = in[i];
        if (join == JOIN_MARK) {
            n++;
            continue;
        }
        joinsBefore = (before == JOIN_DUAL || before == JOIN_CAUSING) && join != JOIN_NONE;
        if (in[i].cp == 0x0644 && i + 1 < count) {
            const unsigned int alef = in[i + 1].cp;
            const int kind = alef == 0x0622 ? 0 : alef == 0x0623 ? 1 : alef == 0x0625 ? 2 : alef == 0x0627 ? 3 : -1;

            if (kind >= 0) {
                out[n++].cp = 0xfef5 + kind * 2 + joinsBefore;
                before = JOIN_RIGHT;
                i++;
                continue;
            }
        }
        for (j = i + 1; j < count; j++) {
            after = RTL_Join(&in[j]);
            if (after != JOIN_MARK)
                break;
            after = JOIN_NONE;
        }
        joinsAfter = (join == JOIN_DUAL || join == JOIN_CAUSING) && after != JOIN_NONE;
        if (form)
            out[n].cp = form->isolated + (joinsBefore && joinsAfter ? 3 : joinsAfter ? 2 : joinsBefore ? 1 : 0);
        n++;
        before = join;
    }
    return n;
}

static void RTL_Reverse(rtlChar_t* c, int count) {
    int i;

    for (i = 0; i < count / 2; i++) {
        const rtlChar_t t = c[i];
        c[i] = c[count - 1 - i];
        c[count - 1 - i] = t;
    }
}

static int RTL_InNumber(const rtlChar_t* c, int i, int count) {
    if (RTL_IsDigit(c[i].cp))
        return 1;
    return (c[i].cp == '.' || c[i].cp == ',' || c[i].cp == ':' || c[i].cp == '/') && i > 0 && i + 1 < count &&
           RTL_IsDigit(c[i - 1].cp) && RTL_IsDigit(c[i + 1].cp);
}

static void RTL_Order(rtlChar_t* c, int count) {
    int i, j;

    RTL_Reverse(c, count);
    for (i = 0; i < count; i = j) {
        j = i + 1;
        if (RTL_InNumber(c, i, count)) {
            while (j < count && RTL_InNumber(c, j, count))
                j++;
            RTL_Reverse(&c[i], j - i);
        } else if (RTL_IsMark(c[i].cp)) {
            while (j < count && RTL_IsMark(c[j].cp))
                j++;
            if (j < count)
                j++;
            RTL_Reverse(&c[i], j - i);
        } else if (c[i].cp == '(' || c[i].cp == ')') {
            c[i].cp ^= '(' ^ ')';
        } else if (c[i].cp == '[' || c[i].cp == ']') {
            c[i].cp ^= '[' ^ ']';
        } else if (c[i].cp == '<' || c[i].cp == '>') {
            c[i].cp ^= '<' ^ '>';
        }
    }
}

static char* RTL_Encode(char* out, unsigned int cp) {
    if (cp < 0x80) {
        *out++ = (char)cp;
    } else if (cp < 0x800) {
        *out++ = (char)(0xc0 | (cp >> 6));
        *out++ = (char)(0x80 | (cp & 0x3f));
    } else if (cp < 0x10000) {
        *out++ = (char)(0xe0 | (cp >> 12));
        *out++ = (char)(0x80 | ((cp >> 6) & 0x3f));
        *out++ = (char)(0x80 | (cp & 0x3f));
    } else {
        *out++ = (char)(0xf0 | (cp >> 18));
        *out++ = (char)(0x80 | ((cp >> 12) & 0x3f));
        *out++ = (char)(0x80 | ((cp >> 6) & 0x3f));
        *out++ = (char)(0x80 | (cp & 0x3f));
    }
    return out;
}

static int RTL_Decode(const char** str, const char* end, unsigned int* cp) {
    const unsigned char* s = (const unsigned char*)*str;
    const int size = s[0] < 0x80 ? 1 : (s[0] & 0xe0) == 0xc0 ? 2 : (s[0] & 0xf0) == 0xe0 ? 3 : (s[0] & 0xf8) == 0xf0 ? 4 : 0;
    int i;

    if (!size || end - *str < size)
        return 0;
    *cp = size == 1 ? s[0] : s[0] & (0x7f >> size);
    for (i = 1; i < size; i++) {
        if ((s[i] & 0xc0) != 0x80)
            return 0;
        *cp = (*cp << 6) | (s[i] & 0x3f);
    }
    *str += size;
    return 1;
}

const char* R_Font_VisualOrder(const char* str, const char** end, int colorCodes, int (*colorCode)(const char*, const char*)) {
    static rtlChar_t in[RTL_MAX_CHARS], out[RTL_MAX_CHARS];
    static char text[RTL_MAX_CHARS * 6 + 1];
    const char* p;
    char *o = text, color = 0;
    int count = 0, n = 0, i, j, last;

    for (p = str; p < *end && (*(const unsigned char*)p < 0xd6 || *(const unsigned char*)p > 0xdd); p++)
        ;
    if (p >= *end)
        return str;

    for (p = str; p < *end;) {
        if (colorCodes && colorCode(p, *end) >= 0) {
            color = p[1];
            p += 2;
            continue;
        }
        if (count == RTL_MAX_CHARS || !RTL_Decode(&p, *end, &in[count].cp))
            return str;
        in[count++].color = color;
    }

    for (i = 0; i < count; i = j) {
        j = i + 1;
        if (!RTL_IsStrong(in[i].cp)) {
            out[n++] = in[i];
            continue;
        }
        for (last = i; j < count && !in[j].color == !in[i].color; j++) {
            if (RTL_IsStrong(in[j].cp) || RTL_IsDigit(in[j].cp) || (RTL_IsMark(in[j].cp) && last == j - 1))
                last = j;
            else if (!RTL_IsNeutral(in[j].cp))
                break;
        }
        j = last + 1;
        last = RTL_Shape(&in[i], j - i, &out[n]);
        RTL_Order(&out[n], last);
        n += last;
    }

    color = 0;
    for (i = 0; i < n; i++) {
        if (out[i].color != color) {
            color = out[i].color;
            *o++ = '^';
            *o++ = color;
        }
        o = RTL_Encode(o, out[i].cp);
    }
    *o = '\0';
    *end = o;
    return text;
}
