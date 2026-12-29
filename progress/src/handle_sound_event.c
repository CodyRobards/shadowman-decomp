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

s32 alSynAllocVoice(void *, SoundState *, VoiceConfig *);
void alSynStartVoice(void *, SoundState *, void *);
void alSynSetPan(void *, SoundState *, u8);
void alSynSetVolume(void *, SoundState *, s16, s32);
void alSynSetPitch(void *, SoundState *, f32);
void alSynSetFXMix(void *, SoundState *, u8);
s32 scale_time_by_pitch(s32, f32);
void queue_timed_event(s32 *, s32, s32);
void remove_queued_events(void *, s32);
void alSynStopVoice(void *, SoundState *);
void alSynFreeVoice(void *, SoundState *);

void handle_sound_event(SoundPlayer *player, SoundEvent *event) {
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
        alSynAllocVoice(player->synth, voice, &config);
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
        alSynStartVoice(player->synth, voice, sound->waveTable);
        voice->state = 1;
        alSynSetPan(player->synth, voice, level);
        alSynSetVolume(player->synth, voice, volume, duration);
        alSynSetPitch(player->synth, voice, pitch);
        alSynSetFXMix(player->synth, voice, voice->fxMix);
        next.type = 6;
        next.sound = voice;
        duration = scale_time_by_pitch(sound->envelope->attackTime, voice->pitch);
        queue_timed_event(player->queue, (s32)&next, duration);
        break;
    case 1:
        if (voice->state != 1 || sound == NULL) {
            break;
        }
        duration = scale_time_by_pitch(sound->envelope->releaseTime, voice->pitch);
        alSynSetVolume(player->synth, voice, 0, duration);
        if (duration != 0) {
            next.type = 7;
            next.sound = voice;
            queue_timed_event(player->queue, (s32)&next, duration);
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
        alSynSetPan(player->synth, voice, level);
        break;
    case 4:
        voice->pitch = event->data.pitch;
        if (voice->pitch < *(const f32 *)0x102124) {
            voice->pitch = *(const f32 *)0x102124;
        }
        if (voice->state == 1) {
            alSynSetPitch(player->synth, voice, voice->pitch);
        }
        break;
    case 8:
        voice->fxMix = event->data.value;
        if (voice->state == 1) {
            alSynSetFXMix(player->synth, voice, voice->fxMix);
        }
        break;
    case 3:
        voice->volume = event->data.volume;
        if (voice->state != 1 || sound == NULL) {
            break;
        }
        decay = (sound->envelope->decayVolume * voice->volume) / 127;
        alSynSetVolume(player->synth, voice, decay, 1000);
        break;
    case 6:
        if (sound->envelope->decayTime != -1) {
            decay = (sound->envelope->decayVolume * voice->volume) / 127;
            duration = scale_time_by_pitch(sound->envelope->decayTime, voice->pitch);
            alSynSetVolume(player->synth, voice, decay, duration);
            next.type = 1;
            next.sound = voice;
            queue_timed_event(player->queue, (s32)&next, duration);
        }
        break;
    case 7:
    endSound:
        alSynStopVoice(player->synth, voice);
        alSynFreeVoice(player->synth, voice);
        remove_queued_events(player->queue, (s32)voice);
        voice->state = 0;
        break;
    }
}
