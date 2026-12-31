#include "q_shared.h"
#include "q_emoji.h"

static int EmojiCompare(const void* a, const void* b) {
    return Q_stricmp(((const chatEmoji_t*)a)->name, ((const chatEmoji_t*)b)->name);
}

static int EmojiSlot(const emojiSet_t* set, const char* name, int len) {
    unsigned hash = 0;
    int i, slot;
    for (i = 0; i < len; i++)
        hash = hash * 33 + (name[i] | 32);
    slot = hash % ARRAY_LEN(set->slots);
    while (set->slots[slot]) {
        const chatEmoji_t* item = &set->entries[set->slots[slot] - 1];
        if (item->length == len + 2 && !Q_stricmpn(item->name, name, len)) break;
        slot = (slot + 1) % ARRAY_LEN(set->slots);
    }
    return slot;
}

const chatEmoji_t* Q_FindEmoji(const emojiSet_t* set, const char* text) {
    int len, id;
    if (*text++ != ':') return NULL;
    for (len = 0; len <= EMOJI_NAME_MAX; len++) {
        char c = text[len];
        if (c == ':' && len) {
            id = set->slots[EmojiSlot(set, text, len)];
            return id ? &set->entries[id - 1] : NULL;
        }
        if (!(c >= 'a' && c <= 'z') && !(c >= 'A' && c <= 'Z') &&
            !(c >= '0' && c <= '9') && c != '-' && c != '_') break;
    }
    return NULL;
}

void Q_LoadEmojis(emojiSet_t* set, const char* config, qhandle_t (*registerPic)(const char*)) {
    int i;
    memset(set, 0, sizeof(*set));
    while (config && *config && set->count < EMOJI_MAX) {
        const char* start = config;
        const char* end;
        chatEmoji_t* item = &set->entries[set->count];
        char path[MAX_QPATH];
        config += strcspn(config, "\r\n");
        end = config;
        config += strspn(config, "\r\n");
        while (start < end && *start <= ' ') start++;
        while (end > start && end[-1] <= ' ') end--;
        // Category headers, comments and paths aren't emoji names.
        if (end == start || end - start > EMOJI_NAME_MAX ||
            strspn(start, "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_-") != (size_t)(end - start))
            continue;
        memcpy(item->name, start, end - start);
        item->name[end - start] = '\0';
        item->length = (int)(end - start) + 2;
        Com_sprintf(path, sizeof(path), EMOJI_DIR "%s.png", item->name);
        item->shader = registerPic(path);
        if (item->shader) set->count++;
    }
    qsort(set->entries, set->count, sizeof(set->entries[0]), EmojiCompare);
    for (i = 0; i < set->count; i++) {
        const chatEmoji_t* item = &set->entries[i];
        set->slots[EmojiSlot(set, item->name, item->length - 2)] = i + 1;
    }
}

// Leave the player name and team/location prefix in the original text run.
const char* Q_EmojiBody(const char* text, int sender) {
    const char* delimiter = sender >= 0 ? strstr(text, ": ") : NULL;
    return delimiter ? delimiter + 2 : text;
}
