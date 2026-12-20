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

static portable_samplepair_t paintbuffer[PAINTBUFFER_SIZE];
static int snd_vol;

int* snd_p;
int snd_linear_count;
short* snd_out;

#if !id386

void S_WriteLinearBlastStereo16(void) {
    int i;
    int val;

    for (i = 0; i < snd_linear_count; i += 2) {
        val = snd_p[i] >> 8;
        if (val > 0x7fff)
            snd_out[i] = 0x7fff;
        else if (val < -32768)
            snd_out[i] = -32768;
        else
            snd_out[i] = val;

        val = snd_p[i + 1] >> 8;
        if (val > 0x7fff)
            snd_out[i + 1] = 0x7fff;
        else if (val < -32768)
            snd_out[i + 1] = -32768;
        else
            snd_out[i + 1] = val;
    }
}
#elif defined(__GNUC__)
void S_WriteLinearBlastStereo16(void);
#else

__declspec(naked) void S_WriteLinearBlastStereo16(void) {
    __asm {

 push edi
 push ebx
 mov ecx,ds:dword ptr[snd_linear_count]
 mov ebx,ds:dword ptr[snd_p]
 mov edi,ds:dword ptr[snd_out]
LWLBLoopTop:
 mov eax,ds:dword ptr[-8+ebx+ecx*4]
 sar eax,8
 cmp eax,07FFFh
 jg LClampHigh
 cmp eax,0FFFF8000h
 jnl LClampDone
 mov eax,0FFFF8000h
 jmp LClampDone
LClampHigh:
 mov eax,07FFFh
LClampDone:
 mov edx,ds:dword ptr[-4+ebx+ecx*4]
 sar edx,8
 cmp edx,07FFFh
 jg LClampHigh2
 cmp edx,0FFFF8000h
 jnl LClampDone2
 mov edx,0FFFF8000h
 jmp LClampDone2
LClampHigh2:
 mov edx,07FFFh
LClampDone2:
 shl edx,16
 and eax,0FFFFh
 or edx,eax
 mov ds:dword ptr[-4+edi+ecx*2],edx
 sub ecx,2
 jnz LWLBLoopTop
 pop ebx
 pop edi
 ret
    }
}

#endif

void S_TransferStereo16(unsigned long* pbuf, int endtime) {
    int lpos;
    int ls_paintedtime;

    snd_p = (int*)paintbuffer;
    ls_paintedtime = s_paintedtime;

    while (ls_paintedtime < endtime) {
        lpos = ls_paintedtime % dma.fullsamples;

        snd_out = (short*)pbuf + (lpos << 1);

        snd_linear_count = dma.fullsamples - lpos;
        if (ls_paintedtime + snd_linear_count > endtime)
            snd_linear_count = endtime - ls_paintedtime;

        snd_linear_count <<= 1;

        S_WriteLinearBlastStereo16();

        snd_p += snd_linear_count;
        ls_paintedtime += (snd_linear_count >> 1);

        if (CL_VideoRecording())
            CL_WriteAVIAudioFrame((byte*)snd_out, snd_linear_count << 1);
    }
}

void S_TransferPaintBuffer(int endtime) {
    int out_idx;
    int count;
    int* p;
    int step;
    int val;
    int i;
    unsigned long* pbuf;

    pbuf = (unsigned long*)dma.buffer;

    if (s_testsound->integer) {
        count = (endtime - s_paintedtime);
        for (i = 0; i < count; i++)
            paintbuffer[i].left = paintbuffer[i].right = sin((s_paintedtime + i) * 0.1) * 20000 * 256;
    }

    if (dma.samplebits == 16 && dma.channels == 2) {
        S_TransferStereo16(pbuf, endtime);
    } else {
        p = (int*)paintbuffer;
        count = (endtime - s_paintedtime) * dma.channels;
        out_idx = ((unsigned int)s_paintedtime * dma.channels) % dma.samples;
        step = 3 - MIN(dma.channels, 2);

        if ((dma.isfloat) && (dma.samplebits == 32)) {
            float* out = (float*)pbuf;
            for (i = 0; i < count; i++) {
                if ((i % dma.channels) >= 2) {
                    val = 0;
                } else {
                    val = *p >> 8;
                    p += step;
                }
                if (val > 0x7fff)
                    val = 0x7fff;
                else if (val < -32767)
                    val = -32767;
                out[out_idx] = ((float)val) / 32767.0f;
                out_idx = (out_idx + 1) % dma.samples;
            }
        } else if (dma.samplebits == 16) {
            short* out = (short*)pbuf;
            for (i = 0; i < count; i++) {
                if ((i % dma.channels) >= 2) {
                    val = 0;
                } else {
                    val = *p >> 8;
                    p += step;
                }
                if (val > 0x7fff)
                    val = 0x7fff;
                else if (val < -32768)
                    val = -32768;
                out[out_idx] = val;
                out_idx = (out_idx + 1) % dma.samples;
            }
        } else if (dma.samplebits == 8) {
            unsigned char* out = (unsigned char*)pbuf;
            for (i = 0; i < count; i++) {
                if ((i % dma.channels) >= 2) {
                    val = 0;
                } else {
                    val = *p >> 8;
                    p += step;
                }
                if (val > 0x7fff)
                    val = 0x7fff;
                else if (val < -32768)
                    val = -32768;
                out[out_idx] = (val >> 8) + 128;
                out_idx = (out_idx + 1) % dma.samples;
            }
        }
    }
}

static void S_PaintChannelFrom16_scalar(channel_t* ch, const sfx_t* sc, int count, int sampleOffset, int bufferOffset) {
    int data, aoff, boff;
    int leftvol, rightvol;
    int i, j;
    portable_samplepair_t* samp;
    sndBuffer* chunk;
    short* samples;
    float ooff, fdata[2], fdiv, fleftvol, frightvol;

    if (sc->soundChannels <= 0) {
        return;
    }

    samp = &paintbuffer[bufferOffset];

    if (ch->doppler) {
        sampleOffset = sampleOffset * ch->oldDopplerScale;
    }

    if (sc->soundChannels == 2) {
        sampleOffset *= sc->soundChannels;

        if (sampleOffset & 1) {
            sampleOffset &= ~1;
        }
    }

    chunk = sc->soundData;
    while (sampleOffset >= SND_CHUNK_SIZE) {
        chunk = chunk->next;
        sampleOffset -= SND_CHUNK_SIZE;
        if (!chunk) {
            chunk = sc->soundData;
        }
    }

    if (!ch->doppler || ch->dopplerScale == 1.0f) {
        leftvol = ch->leftvol * snd_vol;
        rightvol = ch->rightvol * snd_vol;
        samples = chunk->sndChunk;
        for (i = 0; i < count; i++) {
            data = samples[sampleOffset++];
            samp[i].left += (data * leftvol) >> 8;

            if (sc->soundChannels == 2) {
                data = samples[sampleOffset++];
            }
            samp[i].right += (data * rightvol) >> 8;

            if (sampleOffset == SND_CHUNK_SIZE) {
                chunk = chunk->next;
                samples = chunk->sndChunk;
                sampleOffset = 0;
            }
        }
    } else {
        fleftvol = ch->leftvol * snd_vol;
        frightvol = ch->rightvol * snd_vol;

        ooff = sampleOffset;
        samples = chunk->sndChunk;

        for (i = 0; i < count; i++) {
            aoff = ooff;
            ooff = ooff + ch->dopplerScale * sc->soundChannels;
            boff = ooff;
            fdata[0] = fdata[1] = 0;
            for (j = aoff; j < boff; j += sc->soundChannels) {
                if (j == SND_CHUNK_SIZE) {
                    chunk = chunk->next;
                    if (!chunk) {
                        chunk = sc->soundData;
                    }
                    samples = chunk->sndChunk;
                    ooff -= SND_CHUNK_SIZE;
                }
                if (sc->soundChannels == 2) {
                    fdata[0] += samples[j & (SND_CHUNK_SIZE - 1)];
                    fdata[1] += samples[(j + 1) & (SND_CHUNK_SIZE - 1)];
                } else {
                    fdata[0] += samples[j & (SND_CHUNK_SIZE - 1)];
                    fdata[1] += samples[j & (SND_CHUNK_SIZE - 1)];
                }
            }
            fdiv = 256 * (boff - aoff) / sc->soundChannels;
            samp[i].left += (fdata[0] * fleftvol) / fdiv;
            samp[i].right += (fdata[1] * frightvol) / fdiv;
        }
    }
}

static void S_PaintChannelFrom16(channel_t* ch, const sfx_t* sc, int count, int sampleOffset, int bufferOffset) {
    if (ch->hrtf &&
        S_HrtfPaint(ch, sc, count, sampleOffset, &paintbuffer[bufferOffset], snd_vol, ch >= loop_channels && ch < loop_channels + MAX_CHANNELS)) {
        return;
    }
    S_PaintChannelFrom16_scalar(ch, sc, count, sampleOffset, bufferOffset);
}

static int S_MixVoiceSample(int game, float volume, int64_t voice) {
    int64_t mixed = (int64_t)(game * (double)volume) + voice;

    if (mixed > INT_MAX)
        return INT_MAX;
    if (mixed < INT_MIN)
        return INT_MIN;
    return (int)mixed;
}

// Apply the envelope to game audio and music before adding received speech.
static void S_PaintVoice(int end) {
    static int64_t voice[PAINTBUFFER_SIZE];
    static int64_t attackStart, releaseStart;
    static int previousStart;
    int attack = dma.speed / 10;
    int release = dma.speed / 2;
    int count = end - s_paintedtime;
    int first = end, last = s_paintedtime;
    int i, slot;

    Com_Memset(voice, 0, count * sizeof(voice[0]));
    for (slot = 0; slot < MAX_VOICE_CHANNELS; slot++) {
        voiceChannel_t* vc = &s_voiceChannels[slot];
        int from, to, gain;

        if (vc->start >= vc->end || vc->start >= end)
            continue;
        from = vc->start > s_paintedtime ? vc->start : s_paintedtime;
        to = vc->end < end ? vc->end : end;
        // Successive DMA mix windows overlap. Keep the samples we may paint again.
        vc->start = from;
        gain = (int)(s_voiceVolume->value * vc->volume * 256.0f);
        if (from >= to || gain <= 0)
            continue;
        if (from < first)
            first = from;
        if (vc->end > last)
            last = vc->end;
        for (i = from; i < to; i++)
            voice[i - s_paintedtime] += vc->samples[i & (MAX_VOICE_SAMPLES - 1)] * gain;
    }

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
        paintbuffer[i].left = S_MixVoiceSample(paintbuffer[i].left, volume, voice[i]);
        paintbuffer[i].right = S_MixVoiceSample(paintbuffer[i].right, volume, voice[i]);
    }
}

void S_PaintChannels(int endtime) {
    int i;
    int end;
    int stream;
    channel_t* ch;
    sfx_t* sc;
    int ltime, count;
    int sampleOffset;

    snd_vol = s_volume->value * 255;

    while (s_paintedtime < endtime) {
        end = endtime;
        if (endtime - s_paintedtime > PAINTBUFFER_SIZE) {
            end = s_paintedtime + PAINTBUFFER_SIZE;
        }

        Com_Memset(paintbuffer, 0, sizeof(paintbuffer));
        for (stream = 0; stream < MAX_RAW_STREAMS; stream++) {
            if (s_rawend[stream] >= s_paintedtime) {
                const portable_samplepair_t* rawsamples = s_rawsamples[stream];
                const int stop = (end < s_rawend[stream]) ? end : s_rawend[stream];
                for (i = s_paintedtime; i < stop; i++) {
                    const int s = i & (MAX_RAW_SAMPLES - 1);
                    paintbuffer[i - s_paintedtime].left += rawsamples[s].left;
                    paintbuffer[i - s_paintedtime].right += rawsamples[s].right;
                }
            }
        }

        ch = s_channels;
        for (i = 0; i < MAX_CHANNELS; i++, ch++) {
            if (!ch->thesfx || (ch->leftvol < 0.25 && ch->rightvol < 0.25)) {
                continue;
            }

            ltime = s_paintedtime;
            sc = ch->thesfx;

            if (sc->soundData == NULL || sc->soundLength == 0) {
                continue;
            }

            sampleOffset = ltime - ch->startSample;
            count = end - ltime;
            if (sampleOffset + count > sc->soundLength) {
                count = sc->soundLength - sampleOffset;
            }

            if (count > 0) {
                S_PaintChannelFrom16(ch, sc, count, sampleOffset, ltime - s_paintedtime);
            }
        }

        ch = loop_channels;
        for (i = 0; i < numLoopChannels; i++, ch++) {
            if (!ch->thesfx || (!ch->leftvol && !ch->rightvol)) {
                continue;
            }

            ltime = s_paintedtime;
            sc = ch->thesfx;

            if (sc->soundData == NULL || sc->soundLength == 0) {
                continue;
            }
            do {
                sampleOffset = (ltime % sc->soundLength);

                count = end - ltime;
                if (sampleOffset + count > sc->soundLength) {
                    count = sc->soundLength - sampleOffset;
                }

                if (count > 0) {
                    S_PaintChannelFrom16(ch, sc, count, sampleOffset, ltime - s_paintedtime);
                    ltime += count;
                }
            } while (ltime < end);
        }

        S_PaintVoice(end);
        S_TransferPaintBuffer(end);
        s_paintedtime = end;
    }
}
