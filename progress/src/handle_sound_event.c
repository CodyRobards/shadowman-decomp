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
void queue_timed_event(void *, void *, s32);
void remove_queued_events(void *, void *);
void alSynStopVoice(void *, SoundState *);
void alSynFreeVoice(void *, SoundState *);
extern const f32 D_00102124; /* lowest pitch a voice may be tuned to */

/**
 * Handles one sound event pulled from the player's event queue: starts a sound
 * (allocates a voice, applies its volume/pan/pitch/fx and schedules the decay),
 * releases or ends it, and forwards live pan/volume/pitch/fx changes to the
 * synth. Events it cannot use are ignored, and the end event stops, frees and
 * unqueues the voice.
 */
void handle_sound_event(SoundPlayer *player, SoundEvent *event) {
    SoundState *voice = event->sound;
    SoundSample *sound = voice->sound;
    VoiceConfig config;
    SoundEvent next;
    s16 volume, pan, clampedPan;
    s32 scaledVolume;
    s32 duration;
    f32 pitch;

    switch (event->type) {
    case SOUND_EVENT_START:
        if (voice->state != SOUND_VOICE_IDLE || sound == NULL) {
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
            clampedPan = pan;
        } else {
            clampedPan = 127;
        }
        duration = sound->envelope->attackTime;
        pitch = voice->pitch;
        alSynStartVoice(player->synth, voice, sound->waveTable);
        voice->state = SOUND_VOICE_PLAYING;
        alSynSetPan(player->synth, voice, clampedPan);
        alSynSetVolume(player->synth, voice, volume, duration);
        alSynSetPitch(player->synth, voice, pitch);
        alSynSetFXMix(player->synth, voice, voice->fxMix);
        next.type = SOUND_EVENT_DECAY;
        next.sound = voice;
        duration = scale_time_by_pitch(sound->envelope->attackTime, voice->pitch);
        queue_timed_event(player->queue, &next, duration);
        break;
    case SOUND_EVENT_RELEASE:
        if (voice->state != SOUND_VOICE_PLAYING || sound == NULL) {
            break;
        }
        duration = scale_time_by_pitch(sound->envelope->releaseTime, voice->pitch);
        alSynSetVolume(player->synth, voice, 0, duration);
        if (duration != 0) {
            next.type = SOUND_EVENT_END;
            next.sound = voice;
            queue_timed_event(player->queue, &next, duration);
            voice->state = SOUND_VOICE_RELEASING;
            break;
        }
        goto endSound;
    case SOUND_EVENT_PAN:
        voice->pan = event->data.value;
        if (voice->state != SOUND_VOICE_PLAYING || sound == NULL) {
            break;
        }
        pan = sound->samplePan + (voice->pan - 64);
        if (pan < 0) {
            pan = 0;
        }
        if (pan < 127) {
            clampedPan = pan;
        } else {
            clampedPan = 127;
        }
        alSynSetPan(player->synth, voice, clampedPan);
        break;
    case SOUND_EVENT_PITCH:
        voice->pitch = event->data.pitch;
        if (voice->pitch < D_00102124) {
            voice->pitch = D_00102124;
        }
        if (voice->state == SOUND_VOICE_PLAYING) {
            alSynSetPitch(player->synth, voice, voice->pitch);
        }
        break;
    case SOUND_EVENT_FX_MIX:
        voice->fxMix = event->data.value;
        if (voice->state == SOUND_VOICE_PLAYING) {
            alSynSetFXMix(player->synth, voice, voice->fxMix);
        }
        break;
    case SOUND_EVENT_VOLUME:
        voice->volume = event->data.volume;
        if (voice->state != SOUND_VOICE_PLAYING || sound == NULL) {
            break;
        }
        scaledVolume = (sound->envelope->decayVolume * voice->volume) / 127;
        alSynSetVolume(player->synth, voice, scaledVolume, 1000);
        break;
    case SOUND_EVENT_DECAY:
        if (sound->envelope->decayTime != -1) {
            scaledVolume = (sound->envelope->decayVolume * voice->volume) / 127;
            duration = scale_time_by_pitch(sound->envelope->decayTime, voice->pitch);
            alSynSetVolume(player->synth, voice, scaledVolume, duration);
            next.type = SOUND_EVENT_RELEASE;
            next.sound = voice;
            queue_timed_event(player->queue, &next, duration);
        }
        break;
    case SOUND_EVENT_END:
    endSound:
        alSynStopVoice(player->synth, voice);
        alSynFreeVoice(player->synth, voice);
        remove_queued_events(player->queue, voice);
        voice->state = SOUND_VOICE_IDLE;
        break;
    }
}
