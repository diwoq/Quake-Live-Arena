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
#include "../qcommon/q_shared.h"
#include "../qcommon/qcommon.h"
#include "snd_public.h"

#define PAINTBUFFER_SIZE 8192

#define SND_CHUNK_SIZE 2048

typedef struct {
    float left;
    float right;
} paintSample_t;

typedef struct sndBuffer_s {
    short sndChunk[SND_CHUNK_SIZE];
    struct sndBuffer_s* next;
    int size;
} sndBuffer;

typedef struct {
    float left;
    float right;
    int end;
    int id;
    double dopplerPos;
} mixGain_t;

typedef struct sfx_s {
    sndBuffer* soundData;
    qboolean defaultSound;
    qboolean inMemory;
    qboolean loading;
    int soundLength;
    int soundChannels;
    int seam;
    float gain;
    char soundName[MAX_QPATH];
    int lastTimeUsed;
    mixGain_t mixed;
    struct sfx_s* next;
} sfx_t;

typedef struct {
    int channels;
    int samplebits;
    int speed;
} dma_t;

#define START_SAMPLE_IMMEDIATE 0x7fffffff

typedef struct {
    vec3_t dir;
    float gain;
    int id;
} hrtfState_t;

typedef struct loopSound_s {
    vec3_t origin;
    sfx_t* sfx;
    int mergeFrame;
    qboolean active;
    qboolean listed;
    int framenum;
    int id;
    vec3_t velocity;
    qboolean doppler;
    float dopplerScale;
    float oldDopplerScale;
    hrtfState_t hrtf;
    mixGain_t mixed;
} loopSound_t;

typedef struct
{
    int allocTime;
    int id;
    int startSample;
    int entnum;
    int entchannel;
    int leftvol;
    int rightvol;
    int ownvol;
    vec3_t origin;
    qboolean fixed_origin;
    sfx_t* thesfx;
    qboolean doppler;
    float dopplerScale;
    float oldDopplerScale;
    vec3_t hrtfDir;
    float hrtfGain;
    hrtfState_t* hrtf;
    mixGain_t* mixed;
} channel_t;

#define WAV_FORMAT_PCM 1

typedef struct {
    int format;
    int rate;
    int width;
    int channels;
    int samples;
    int dataofs;
} wavinfo_t;

typedef struct
{
    void (*Shutdown)(void);
    void (*StartSound)(vec3_t origin, int entnum, int entchannel, sfxHandle_t sfx);
    void (*StartLocalSound)(sfxHandle_t sfx, int channelNum);
    void (*StartLocalSoundVolume)(sfxHandle_t sfx, int channelNum, float volume);
    void (*StartBackgroundTrack)(const char* intro, const char* loop);
    void (*StopBackgroundTrack)(void);
    void (*RawSamples)(int stream, int samples, int rate, int width, int channels, const byte* data, float volume, int entityNum);
    void (*VoiceSamples)(int client, int samples, int rate, const short* data, float volume);
    void (*StopAllSounds)(void);
    void (*ClearLoopingSounds)(qboolean killall);
    void (*AddLoopingSound)(int entityNum, const vec3_t origin, const vec3_t velocity, sfxHandle_t sfx);
    void (*AddRealLoopingSound)(int entityNum, const vec3_t origin, const vec3_t velocity, sfxHandle_t sfx);
    void (*StopLoopingSound)(int entityNum);
    void (*Respatialize)(int entityNum, const vec3_t origin, vec3_t axis[3], int inwater);
    void (*UpdateEntityPosition)(int entityNum, const vec3_t origin);
    void (*Update)(void);
    void (*DisableSounds)(void);
    void (*BeginRegistration)(void);
    sfxHandle_t (*RegisterSound)(const char* sample, qboolean compressed);
    void (*ClearSoundBuffer)(void);
    void (*SoundInfo)(void);
    void (*SoundList)(void);
    void (*SetMute)(qboolean mute);
} soundInterface_t;

extern cvar_t* s_device;

int SND_PlaybackDevice(int index, char* name, int size);

void SND_DeviceList_f(void);

void SNDDMA_Mute(qboolean mute);

qboolean SNDDMA_Init(void);

void SNDDMA_Shutdown(void);

void SNDDMA_Lock(void);

void SNDDMA_Unlock(void);

void SNDDMA_PlayRecorded(const float* data, int frames);

qboolean S_MixSound(float* out, int frames);

#define MAX_CHANNELS 256

extern channel_t s_channels[MAX_CHANNELS];
extern channel_t loop_channels[MAX_CHANNELS];
extern int numLoopChannels;

extern int s_paintedtime;
extern vec3_t listener_forward;
extern vec3_t listener_right;
extern vec3_t listener_up;
extern dma_t dma;

#define MAX_RAW_SAMPLES 65536
#define MAX_RAW_STREAMS 1
extern paintSample_t s_rawsamples[MAX_RAW_STREAMS][MAX_RAW_SAMPLES];
extern int s_rawend[MAX_RAW_STREAMS];

void S_RestartRawSamples(void);

#define MAX_VOICE_CHANNELS MAX_CLIENTS
#define MAX_VOICE_SAMPLES 65536

typedef struct {
    int start;
    int end;
    short samples[MAX_VOICE_SAMPLES];
    float volume;
} voiceChannel_t;

extern voiceChannel_t s_voiceChannels[MAX_VOICE_CHANNELS];

extern cvar_t* s_volume;
extern cvar_t* s_musicVolume;
extern cvar_t* s_voiceVolume;
extern cvar_t* cl_voipGameVolume;
extern cvar_t* s_voiceStep;
extern cvar_t* s_muted;
extern cvar_t* s_doppler;
extern cvar_t* s_hrtf;

extern cvar_t* s_testsound;

qboolean S_LoadSound(sfx_t* sfx);
void S_CloseLoop(sfx_t* sfx);

void SND_free(sndBuffer* v);
sndBuffer* SND_malloc(void);
void SND_setup(void);
void SND_shutdown(void);

void S_PaintStreams(int count);
void S_TakeChannels(void);
void S_PaintChannels(float* out, int count);
void S_MixFilter(void);
void S_Convolve(const float* coef, int taps, const float* x, int n, float* out);
void S_FetchSound(const sfx_t* sc, qboolean loop, int from, int n, int channel, float* out);

#define RESAMPLE_HALF 32
#define RESAMPLE_MAX_PHASES 512
#define RESAMPLE_STREAM_HALF 16
#define RESAMPLE_STREAM_BLOCK 1024
#define RESAMPLE_STREAM_OUT 8192
#define SOUND_MIN_RATE 1000
#define SOUND_MAX_RATE 384000

typedef struct {
    int inRate;
    int outRate;
    int up;
    int down;
    int phases;
    float coef[RESAMPLE_MAX_PHASES][RESAMPLE_STREAM_HALF * 2];
} resampleTable_t;

typedef struct {
    int up;
    int down;
    int index;
    int phase;
    int count;
    short fifo[(RESAMPLE_STREAM_BLOCK + RESAMPLE_STREAM_HALF * 2) * 2];
} resampleStream_t;

void S_ResampleKernel(float* out, int half, double phase, double cutoff);
qboolean S_SupportedRate(int rate);
void S_ResampleReset(resampleStream_t* st);
int S_ResampleStream(resampleStream_t* st, resampleTable_t* table, int inRate, const short* in, int frames, short* out);

qboolean S_HrtfActive(void);
qboolean S_HrtfPaint(const channel_t* ch, const sfx_t* sc, int count, double base, paintSample_t* samp, float vol, qboolean loop);
void S_HrtfShutdown(void);

void S_memoryLoad(sfx_t* sfx);

void S_FreeOldestSound(void);

qboolean S_Base_Init(soundInterface_t* si);
void S_Base_KeepSounds(void);
qboolean S_Base_ReopenDevice(void);
qboolean S_Base_Started(void);
void S_Base_ClearBackgroundLoop(void);