typedef struct {
    f32 pos[3];
    u8 pad0C[0x40];
    f32 strength;
    u8 pad50[4];
    f32 timer;
    u8 pad58[0x1A];
    u8 slot;
    s8 mode;
} EffectEmitter;

typedef struct {
    u8 pad00[9];
    u8 forceActive;
    u8 pad0A[0xA];
    f32 frameDelta;
    u8 pad18[0x30];
    u8 slotActive[4];
} EffectState;

typedef union {
    s32 word;
    u16 half[2];
} SavedWord;

extern SavedWord gSoundGroupIndex;
extern EffectState gEffectState;
extern u8 gEmitterSoundActive;
extern void *gEmitterSounds[];
extern s32 gAltViewActive;
extern s16 D_216BDC[];

void *play_sound_at(EffectEmitter *, s32, s16);
void stop_sound(void *);
s32 random_next(void);
f32 random_offset(f32);
f32 random_scaled(f32);
s32 call_effect_channel_handler(s32, s32);
void place_at_camera_anchor(s32, f32 *);
void spawn_scatter_particle(f32 *, f32 *, f32, f32, s32);
void *spawn_glow_particle(EffectEmitter *, f32, f32, u8, u8, u8);

/**
 * Runs one frame of an effect emitter: the particle-and-sound object that
 * spawn_effect_emitter creates and keeps in gEffectState's per-slot emitter pointer.
 * Its position is re-seated on the camera-motion anchor for its slot, then mode 0
 * keeps a positional loop sound alive and sprays scatter particles plus a glow
 * while ramping strength up, and mode 1 fades strength, silences the sound and
 * drops back to mode 0 once the timer runs out.
 * The scratch word gSoundGroupIndex is parked at -1 for the duration of the update and
 * its low half is restored on the way out.
 */
void update_effect_emitter(EffectEmitter *emitter) {
    f32 velocity[3];
    f32 burstPos[3];
    EffectState *state;
    void **sounds;
    void *sound;
    f32 speed;
    f32 wakeAt;
    f32 stopAt;
    f32 timer;
    s32 mode;
    u32 i;
    u16 saved = gSoundGroupIndex.half[1];

    gSoundGroupIndex.word = -1;
    place_at_camera_anchor(emitter->slot, emitter->pos);
    mode = emitter->mode;
    if (mode == 0)
        goto modeZero;
    if (mode == 1)
        goto modeOne;
    goto restore;

modeZero:
    state = &gEffectState;
    emitter->timer -= state->frameDelta;
    if (emitter->timer <= 0.0f)
        emitter->timer = 0.0f;
    timer = emitter->timer;
    wakeAt = *(f32 *)0x215BE4;
    if (timer <= wakeAt) {
        if (call_effect_channel_handler(5, -100) == -100 || state->forceActive == 1) {
            gEmitterSoundActive = 1;
            sounds = gEmitterSounds;
            if (sounds[emitter->slot] == NULL) {
                sounds[emitter->slot] = play_sound_at(emitter, 127, D_216BDC[0]);
            }
            emitter->timer = *(f32 *)0x215BE8; /* seconds until the sound is re-checked */
        } else {
            gEmitterSoundActive = 0;
            sounds = gEmitterSounds;
            sound = sounds[emitter->slot];
            if (sound != NULL) {
                stop_sound(sound);
                sounds[emitter->slot] = NULL;
            }
            state->slotActive[emitter->slot] = 0;
            emitter->timer = wakeAt;
        }
    }
    if (gEmitterSoundActive == 0)
        goto restore;
    if (gAltViewActive == 0) {
        if (emitter->strength < *(f32 *)0x215BEC) {
            emitter->strength += *(f32 *)0x215BF0;
            speed = random_scaled(*(f32 *)0x215BF4) + emitter->strength * *(f32 *)0x215BF8;
            velocity[0] = random_offset(speed);
            velocity[1] = random_offset(speed);
            velocity[2] = random_offset(speed);
            spawn_scatter_particle(emitter->pos, velocity, 0.99f, 5.0f, 2);
        } else {
            speed = *(f32 *)0x215BFC;
            i = 0;
            do {
                velocity[0] = random_offset(speed);
                velocity[1] = random_offset(speed);
                velocity[2] = random_offset(speed);
                spawn_scatter_particle(emitter->pos, velocity, 0.9f, 15.0f, 2);
                i++;
            } while (i < 3);
            if (random_next() % 10 >= 8) {
                velocity[0] = velocity[2] = 0.0f;
                velocity[1] = random_scaled(*(f32 *)0x215C00) + *(f32 *)0x215C04;
                speed = *(f32 *)0x215C08;
                burstPos[0] = emitter->pos[0] + random_offset(speed);
                burstPos[1] = emitter->pos[1];
                burstPos[2] = emitter->pos[2] + random_offset(speed);
                spawn_scatter_particle(burstPos, velocity, 0.9f, 15.0f, 2);
            }
        }
    }
    spawn_glow_particle(emitter, 2.0f, emitter->strength * *(f32 *)0x215C0C, 0xFF, 0x96, 0);
    goto restore;

modeOne:
    if (emitter->strength > 0.0f)
        emitter->strength -= *(f32 *)0x215C10;
    state = &gEffectState;
    emitter->timer -= state->frameDelta;
    if (emitter->timer <= 0.0f)
        emitter->timer = 0.0f;
    sounds = gEmitterSounds;
    sound = sounds[emitter->slot];
    if (sound != NULL) {
        stop_sound(sound);
        sounds[emitter->slot] = NULL;
    }
    timer = emitter->timer;
    stopAt = *(f32 *)0x215C14;
    if (timer <= stopAt) {
        state->slotActive[emitter->slot] = 0;
        emitter->timer = stopAt;
        emitter->mode = 0;
    }

restore:
    gSoundGroupIndex.word = (s16)saved;
}
