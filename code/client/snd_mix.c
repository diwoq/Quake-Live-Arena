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
#include "snd_local.h"

#define PAINT_SCALE (1.0f / (256.0f * 32768.0f))
#define PAINT_MAX (32767.0f / 32768.0f)
#define DOPPLER_FETCH 16384
#define MIX_RATE 22050
#define MIX_CUTOFF 0.965
#define MIX_BETA 6.5
#define MIX_HALF 24
#define MIX_TAPS 96
#define MIX_BINS 1024
#define MIX_FLOOR 1e-5

typedef struct {
    float left;
    float right;
    float leftStep;
    float rightStep;
} blockGain_t;

static paintSample_t paintbuffer[PAINTBUFFER_SIZE];
static paintSample_t streambuffer[PAINTBUFFER_SIZE];
static channel_t mixChannels[MAX_CHANNELS];
static channel_t mixLoops[MAX_CHANNELS];
static int numMixChannels;
static int numMixLoops;
static float snd_vol;

static float mixCoef[MIX_TAPS];
static float mixIn[2][MIX_TAPS - 1 + PAINTBUFFER_SIZE];
static float mixOut[2][PAINTBUFFER_SIZE];

static double S_MixBessel(double x) {
    double sum = 1.0, term = 1.0;
    int k;

    for (k = 1; k < 32; k++) {
        term *= (x / (2.0 * k)) * (x / (2.0 * k));
        sum += term;
    }
    return sum;
}

static double S_MixResponse(double hz) {
    double sum = 0.0, all = 0.0;
    int i;

    if (hz >= MIX_RATE) {
        return MIX_FLOOR;
    }
    for (i = -MIX_HALF * 2 + 1; i < MIX_HALF * 2; i++) {
        const double d = i * 0.5;
        const double u = d / MIX_HALF;
        const double x = M_PI * MIX_CUTOFF * d;
        const double h = (i ? sin(x) / x : 1.0) * S_MixBessel(MIX_BETA * sqrt(1.0 - u * u));

        sum += h * cos(2.0 * M_PI * hz * d / MIX_RATE);
        all += h;
    }
    return MAX(fabs(sum / all), MIX_FLOOR);
}

void S_MixFilter(void) {
    double level[MIX_BINS], cepstrum[MIX_TAPS], h[MIX_TAPS];
    double sum = 0.0;
    int i, k;

    for (i = 0; i < MIX_BINS; i++) {
        level[i] = log(S_MixResponse((i + 0.5) * dma.speed / (2.0 * MIX_BINS)));
    }
    for (k = 0; k < MIX_TAPS; k++) {
        cepstrum[k] = 0.0;
        for (i = 0; i < MIX_BINS; i++) {
            cepstrum[k] += level[i] * cos(M_PI * k * (i + 0.5) / MIX_BINS);
        }
        cepstrum[k] *= (k ? 2.0 : 1.0) / MIX_BINS;
    }
    for (i = 0; i < MIX_TAPS; i++) {
        h[i] = i ? 0.0 : exp(cepstrum[0]);
        for (k = 1; k <= i; k++) {
            h[i] += k * cepstrum[k] * h[i - k] / i;
        }
        sum += h[i];
    }
    for (i = 0; i < MIX_TAPS; i++) {
        mixCoef[MIX_TAPS - 1 - i] = (float)(h[i] / sum);
    }
    Com_Memset(mixIn, 0, sizeof(mixIn));
}

static float S_ClampSample(float val) {
    return val > PAINT_MAX ? PAINT_MAX : val < -1.0f ? -1.0f : val;
}

static void S_TransferPaintBuffer(float* out, int count) {
    float* left = mixIn[0] + MIX_TAPS - 1;
    float* right = mixIn[1] + MIX_TAPS - 1;
    int i;

    if (s_testsound->integer) {
        for (i = 0; i < count; i++)
            paintbuffer[i].left = paintbuffer[i].right = sin((s_paintedtime + i) * 0.1) * 20000 * 256;
    }

    for (i = 0; i < count; i++) {
        left[i] = S_ClampSample(paintbuffer[i].left * PAINT_SCALE);
        right[i] = S_ClampSample(paintbuffer[i].right * PAINT_SCALE);
    }
    for (i = 0; i < 2; i++) {
        S_Convolve(mixCoef, MIX_TAPS, mixIn[i], count, mixOut[i]);
        memmove(mixIn[i], mixIn[i] + count, (MIX_TAPS - 1) * sizeof(float));
    }

    if (dma.channels == 1) {
        for (i = 0; i < count; i++) {
            out[i] = S_ClampSample(mixOut[0][i] + streambuffer[i].left * PAINT_SCALE);
        }
        return;
    }
    for (i = 0; i < count; i++) {
        out[i * 2] = S_ClampSample(mixOut[0][i] + streambuffer[i].left * PAINT_SCALE);
        out[i * 2 + 1] = S_ClampSample(mixOut[1][i] + streambuffer[i].right * PAINT_SCALE);
    }
}

static qboolean S_BlockGain(const channel_t* ch, int count, qboolean loop, blockGain_t* gain) {
    const float left = ch->leftvol * snd_vol;
    const float right = ch->rightvol * snd_vol;
    mixGain_t* mixed = ch->mixed;
    const qboolean follows = (qboolean)(mixed->end == s_paintedtime && (loop || mixed->id == ch->id));
    const float fromLeft = follows ? mixed->left : left;
    const float fromRight = follows ? mixed->right : right;

    if (!follows) {
        mixed->dopplerPos = -1.0;
    }
    mixed->left = left;
    mixed->right = right;
    mixed->end = s_paintedtime + count;
    mixed->id = ch->id;

    gain->left = fromLeft * ch->thesfx->gain;
    gain->right = fromRight * ch->thesfx->gain;
    gain->leftStep = (left - fromLeft) * ch->thesfx->gain / count;
    gain->rightStep = (right - fromRight) * ch->thesfx->gain / count;
    return (qboolean)(left || right || (!ch->hrtf && (fromLeft || fromRight)));
}

void S_FetchSound(const sfx_t* sc, qboolean loop, int from, int n, int channel, float* out) {
    int i = 0;
    const int len = sc->soundLength;
    const int chans = sc->soundChannels;

    while (i < n) {
        int frame = from + i;
        int sample, offset, run, c;
        const sndBuffer* chunk;
        const short* src;

        if (loop) {
            frame %= len;
            if (frame < 0) {
                frame += len;
            }
        } else if (frame < 0) {
            run = -frame < n - i ? -frame : n - i;
            Com_Memset(out + i, 0, run * sizeof(float));
            i += run;
            continue;
        } else if (frame >= len) {
            Com_Memset(out + i, 0, (n - i) * sizeof(float));
            return;
        }

        sample = frame * chans;
        offset = sample % SND_CHUNK_SIZE;
        chunk = sc->soundData;
        for (c = sample / SND_CHUNK_SIZE; c > 0 && chunk; c--) {
            chunk = chunk->next;
        }
        if (!chunk) {
            Com_Memset(out + i, 0, (n - i) * sizeof(float));
            return;
        }

        run = MIN((SND_CHUNK_SIZE - offset) / chans, MIN(n - i, len - frame));
        src = chunk->sndChunk + offset;
        if (chans == 1) {
            for (c = 0; c < run; c++) {
                out[i + c] = src[c];
            }
        } else if (channel < 0) {
            for (c = 0; c < run; c++) {
                out[i + c] = (src[c * 2] + src[c * 2 + 1]) * 0.5f;
            }
        } else {
            for (c = 0; c < run; c++) {
                out[i + c] = src[c * 2 + channel];
            }
        }
        i += run;
    }
}

static void S_PaintSound(const sfx_t* sc, const blockGain_t* gain, int count, int sampleOffset, int bufferOffset) {
    const sndBuffer* chunk = sc->soundData;
    const int chans = sc->soundChannels;
    int offset = sampleOffset * chans;
    int done = 0;

    while (chunk && offset >= SND_CHUNK_SIZE) {
        chunk = chunk->next;
        offset -= SND_CHUNK_SIZE;
    }

    while (chunk && done < count) {
        const int run = MIN((SND_CHUNK_SIZE - offset) / chans, count - done);
        const short* src = chunk->sndChunk + offset;
        paintSample_t* samp = &paintbuffer[bufferOffset + done];
        const float left = gain->left + gain->leftStep * (bufferOffset + done);
        const float right = gain->right + gain->rightStep * (bufferOffset + done);
        const float leftStep = gain->leftStep;
        const float rightStep = gain->rightStep;
        int i;

        if (chans == 1) {
            for (i = 0; i < run; i++) {
                const float data = src[i] * (1.0f / 256.0f);

                samp[i].left += data * (left + leftStep * i);
                samp[i].right += data * (right + rightStep * i);
            }
        } else {
            for (i = 0; i < run; i++) {
                samp[i].left += src[i * 2] * (1.0f / 256.0f) * (left + leftStep * i);
                samp[i].right += src[i * 2 + 1] * (1.0f / 256.0f) * (right + rightStep * i);
            }
        }
        done += run;
        offset = 0;
        chunk = chunk->next;
    }
}

static void S_PaintDoppler(const sfx_t* sc, const blockGain_t* gain, int count, double pos, float step, int bufferOffset) {
    static float data[2][DOPPLER_FETCH];
    const int chans = sc->soundChannels;
    int done = 0;

    while (done < count) {
        const int n = MIN(count - done, MAX(1, (int)((DOPPLER_FETCH - 3) / step)));
        const int from = (int)floor(pos);
        const int need = MIN(DOPPLER_FETCH, (int)floor(pos + (double)step * n) - from + 2);
        const double base = pos - from;
        int c, i, j;

        for (c = 0; c < chans; c++) {
            S_FetchSound(sc, qtrue, from, need, c, data[c]);
        }
        for (i = 0; i < n; i++) {
            const double at = base + (double)step * i;
            const float left = (gain->left + gain->leftStep * (bufferOffset + done + i)) * (1.0f / 256.0f);
            const float right = (gain->right + gain->rightStep * (bufferOffset + done + i)) * (1.0f / 256.0f);
            float v[2];

            for (c = 0; c < chans; c++) {
                const int a = (int)at;

                if (step < 2.0f) {
                    const float t = (float)(at - a);

                    v[c] = data[c][a] + (data[c][a + 1] - data[c][a]) * t;
                } else {
                    const int b = MIN((int)(at + step), DOPPLER_FETCH);
                    float sum = 0.0f;

                    for (j = a; j < b; j++) {
                        sum += data[c][j];
                    }
                    v[c] = sum / MAX(1, b - a);
                }
            }
            paintbuffer[bufferOffset + done + i].left += v[0] * left;
            paintbuffer[bufferOffset + done + i].right += v[chans - 1] * right;
        }
        done += n;
        pos += (double)step * n;
    }
}

static void S_PaintChannel(channel_t* ch, const sfx_t* sc, const blockGain_t* gain, int count, int sampleOffset, int bufferOffset, qboolean loop) {
    const float step = ch->doppler && ch->dopplerScale > 0.0f ? ch->dopplerScale : 1.0f;
    double pos = sampleOffset;

    if (sc->soundChannels <= 0) {
        return;
    }
    if (step != 1.0f) {
        if (ch->mixed->dopplerPos >= 0.0) {
            pos = ch->mixed->dopplerPos;
        }
        ch->mixed->dopplerPos = fmod(pos + (double)step * count, sc->soundLength);
    } else {
        ch->mixed->dopplerPos = -1.0;
    }

    if (ch->hrtf && S_HrtfPaint(ch, sc, count, pos, &paintbuffer[bufferOffset], snd_vol * sc->gain, loop)) {
        return;
    }
    if (step != 1.0f) {
        S_PaintDoppler(sc, gain, count, pos, step, bufferOffset);
    } else {
        S_PaintSound(sc, gain, count, sampleOffset, bufferOffset);
    }
}

static float voice[PAINTBUFFER_SIZE];
static int voiceFirst, voiceLast;

// Snapshot speech while the channel lock is held, alongside the raw streams.
static void S_TakeVoice(int count) {
    const int end = s_paintedtime + count;
    int i, slot;

    voiceFirst = end;
    voiceLast = s_paintedtime;
    Com_Memset(voice, 0, count * sizeof(voice[0]));
    for (slot = 0; slot < MAX_VOICE_CHANNELS; slot++) {
        voiceChannel_t* vc = &s_voiceChannels[slot];
        int from, to;
        float gain;

        if (vc->start >= vc->end || vc->start >= end)
            continue;
        from = vc->start > s_paintedtime ? vc->start : s_paintedtime;
        to = vc->end < end ? vc->end : end;
        // Successive DMA mix windows overlap. Keep the samples we may paint again.
        vc->start = from;
        gain = (s_voiceVolume->value * vc->volume * 256.0f);
        if (from >= to || gain <= 0)
            continue;
        if (from < voiceFirst)
            voiceFirst = from;
        if (vc->end > voiceLast)
            voiceLast = vc->end;
        for (i = from; i < to; i++)
            voice[i - s_paintedtime] += vc->samples[i & (MAX_VOICE_SAMPLES - 1)] * gain;
    }
}

// Apply the envelope to game audio and music before adding received speech.
static void S_PaintVoice(int count) {
    static int64_t attackStart, releaseStart;
    static int previousStart;
    int attack = dma.speed / 10;
    int release = dma.speed / 2;
    const int first = voiceFirst, last = voiceLast;
    int i;

    // Use sample timestamps so repainting a window cannot speed up the envelope.
    if (s_paintedtime < previousStart)
        releaseStart = 0;
    previousStart = s_paintedtime;
    if (first < last) {
        if (!releaseStart || first >= releaseStart + release)
            attackStart = first;
        else if (first >= releaseStart)
            attackStart = first - (releaseStart + release - first) * attack / release;
        if ((int64_t)last + dma.speed * 3 / 10 > releaseStart)
            releaseStart = (int64_t)last + dma.speed * 3 / 10;
    } else if (!releaseStart || s_paintedtime >= releaseStart + release) {
        return;
    }
    for (i = 0; i < count; i++) {
        int time = s_paintedtime + i;
        float duck, volume;

        if (time < attackStart)
            continue;
        if (time < releaseStart)
            duck = (float)(time - attackStart) / attack;
        else
            duck = 1 - (float)(time - releaseStart) / release;
        if (duck < 0)
            break;
        if (duck > 1)
            duck = 1;
        volume = 1 - duck * (1 - cl_voipGameVolume->value);
        paintbuffer[i].left *= volume;
        streambuffer[i].left = streambuffer[i].left * volume + voice[i];
        paintbuffer[i].right *= volume;
        streambuffer[i].right = streambuffer[i].right * volume + voice[i];
    }
}

void S_PaintStreams(int count) {
    const int end = s_paintedtime + count;
    int stream;
    int i;

    Com_Memset(streambuffer, 0, count * sizeof(streambuffer[0]));
    for (stream = 0; stream < MAX_RAW_STREAMS; stream++) {
        const paintSample_t* rawsamples = s_rawsamples[stream];
        const int stop = MIN(end, s_rawend[stream]);

        for (i = s_paintedtime; i < stop; i++) {
            const int s = i & (MAX_RAW_SAMPLES - 1);

            streambuffer[i - s_paintedtime].left += rawsamples[s].left;
            streambuffer[i - s_paintedtime].right += rawsamples[s].right;
        }
    }

    S_TakeVoice(count);
}

void S_TakeChannels(void) {
    int i;

    numMixChannels = 0;
    for (i = 0; i < MAX_CHANNELS; i++) {
        if (s_channels[i].thesfx) {
            mixChannels[numMixChannels++] = s_channels[i];
        }
    }
    numMixLoops = numLoopChannels;
    Com_Memcpy(mixLoops, loop_channels, numMixLoops * sizeof(mixLoops[0]));
}

void S_PaintChannels(float* out, int count) {
    const int end = s_paintedtime + count;
    blockGain_t gain;
    int i;

    snd_vol = s_volume->value * 255.0f;
    Com_Memset(paintbuffer, 0, count * sizeof(paintbuffer[0]));

    for (i = 0; i < numMixChannels; i++) {
        channel_t* ch = &mixChannels[i];
        const sfx_t* sc = ch->thesfx;
        int offset, run;

        if (!S_BlockGain(ch, count, qfalse, &gain) || !sc->soundData || !sc->soundLength) {
            continue;
        }

        offset = s_paintedtime - ch->startSample;
        run = MIN(count, sc->soundLength - offset);
        if (run > 0) {
            S_PaintChannel(ch, sc, &gain, run, offset, 0, qfalse);
        }
    }

    for (i = 0; i < numMixLoops; i++) {
        channel_t* ch = &mixLoops[i];
        const sfx_t* sc = ch->thesfx;
        int time = s_paintedtime;

        if (!sc || !S_BlockGain(ch, count, qtrue, &gain) || !sc->soundData || !sc->soundLength) {
            continue;
        }

        while (time < end) {
            const int offset = time % sc->soundLength;
            const int run = MIN(end - time, sc->soundLength - offset);

            S_PaintChannel(ch, sc, &gain, run, offset, time - s_paintedtime, qtrue);
            time += run;
        }
    }

    S_PaintVoice(count);
    S_TransferPaintBuffer(out, count);
    s_paintedtime = end;
}
