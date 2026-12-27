#include "common_local_source_30064771314.h"

typedef struct {
    s32 attackTime, decayTime, releaseTime;
    u8 attackVolume, decayVolume;
} SoundEnvelope;

typedef struct {
    SoundEnvelope *envelope;
    void *keyMap;
    void *waveTable;
    u8 samplePan;
} SoundSample;

typedef struct {
    u8 voice[0x1C];
    SoundSample *sound;
    s16 priority;
    f32 pitch;
    s32 state;
    s16 volume;
    u8 pan, fxMix;
} SoundState;

typedef struct {
    u8 pad00[0x14];
    s32 queue[9];
    void *synth;
} SoundPlayer;

typedef struct {
    s16 type;
    SoundState *sound;
    union {
        f32 pitch;
        s16 volume;
        u8 value;
    } data;
    s32 reserved;
} SoundEvent;

typedef struct {
    s16 priority;
    s16 fxBus;
    u8 unityPitch;
} VoiceConfig;

s32 func_8010FE60(void *, SoundState *, VoiceConfig *);
void func_80110390(void *, SoundState *, void *);
void func_801101B0(void *, SoundState *, u8);
void func_801102D0(void *, SoundState *, s16, s32);
void func_80110240(void *, SoundState *, f32);
void func_80110100(void *, SoundState *, u8);
s32 func_8010F800(s32, f32);
void func_8010F9A4(s32 *, s32, s32);
void func_8010F758(void *, s32);
void alSynStopVoice(void *, SoundState *);
void alSynFreeVoice(void *, SoundState *);

void func_8010F290(SoundPlayer *player, SoundEvent *event) {
    SoundState *voice = event->sound;
    SoundSample *sound = voice->sound;
    VoiceConfig config;
    SoundEvent next;
    s16 volume, pan, level;
    s32 decay;
    s32 duration;
    f32 pitch;

    switch (event->type) {
    case 0:
        if (voice->state != 0 || sound == NULL) {
            break;
        }
        config.fxBus = 0;
        config.priority = voice->priority;
        config.unityPitch = 0;
        func_8010FE60(player->synth, voice, &config);
        volume = (sound->envelope->attackVolume * voice->volume) / 127;
        pan = sound->samplePan + (voice->pan - 64);
        if (pan < 0) {
            pan = 0;
        }
        if (pan < 127) {
            level = pan;
        } else {
            level = 127;
        }
        duration = sound->envelope->attackTime;
        pitch = voice->pitch;
        func_80110390(player->synth, voice, sound->waveTable);
        voice->state = 1;
        func_801101B0(player->synth, voice, level);
        func_801102D0(player->synth, voice, volume, duration);
        func_80110240(player->synth, voice, pitch);
        func_80110100(player->synth, voice, voice->fxMix);
        next.type = 6;
        next.sound = voice;
        duration = func_8010F800(sound->envelope->attackTime, voice->pitch);
        func_8010F9A4(player->queue, (s32)&next, duration);
        break;
    case 1:
        if (voice->state != 1 || sound == NULL) {
            break;
        }
        duration = func_8010F800(sound->envelope->releaseTime, voice->pitch);
        func_801102D0(player->synth, voice, 0, duration);
        if (duration != 0) {
            next.type = 7;
            next.sound = voice;
            func_8010F9A4(player->queue, (s32)&next, duration);
            voice->state = 2;
            break;
        }
        goto endSound;
    case 2:
        voice->pan = event->data.value;
        if (voice->state != 1 || sound == NULL) {
            break;
        }
        pan = sound->samplePan + (voice->pan - 64);
        if (pan < 0) {
            pan = 0;
        }
        if (pan < 127) {
            level = pan;
        } else {
            level = 127;
        }
        func_801101B0(player->synth, voice, level);
        break;
    case 4:
        voice->pitch = event->data.pitch;
        if (voice->pitch < *(const f32 *)0x102124) {
            voice->pitch = *(const f32 *)0x102124;
        }
        if (voice->state == 1) {
            func_80110240(player->synth, voice, voice->pitch);
        }
        break;
    case 8:
        voice->fxMix = event->data.value;
        if (voice->state == 1) {
            func_80110100(player->synth, voice, voice->fxMix);
        }
        break;
    case 3:
        voice->volume = event->data.volume;
        if (voice->state != 1 || sound == NULL) {
            break;
        }
        decay = (sound->envelope->decayVolume * voice->volume) / 127;
        func_801102D0(player->synth, voice, decay, 1000);
        break;
    case 6:
        if (sound->envelope->decayTime != -1) {
            decay = (sound->envelope->decayVolume * voice->volume) / 127;
            duration = func_8010F800(sound->envelope->decayTime, voice->pitch);
            func_801102D0(player->synth, voice, decay, duration);
            next.type = 1;
            next.sound = voice;
            func_8010F9A4(player->queue, (s32)&next, duration);
        }
        break;
    case 7:
    endSound:
        alSynStopVoice(player->synth, voice);
        alSynFreeVoice(player->synth, voice);
        func_8010F758(player->queue, (s32)voice);
        voice->state = 0;
        break;
    }
}
