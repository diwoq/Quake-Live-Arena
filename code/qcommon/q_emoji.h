// OSP2-BE chat shortcodes. Each module owns its renderer handles.
#pragma once

#define EMOJI_DIR "gfx/2d/emoji/"
#define EMOJI_CONFIG EMOJI_DIR "emoji.cfg"
#define EMOJI_MAX 512
#define EMOJI_NAME_MAX 31

typedef struct {
    char name[EMOJI_NAME_MAX + 1];
    int length;
    qhandle_t shader;
} chatEmoji_t;

typedef struct {
    chatEmoji_t entries[EMOJI_MAX];
    int count;
    int slots[EMOJI_MAX * 2];
} emojiSet_t;

void Q_LoadEmojis(emojiSet_t* set, const char* config, qhandle_t (*registerPic)(const char*));
const chatEmoji_t* Q_FindEmoji(const emojiSet_t* set, const char* text);
const char* Q_EmojiBody(const char* text, int sender);
