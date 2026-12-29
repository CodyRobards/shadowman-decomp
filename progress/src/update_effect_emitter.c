typedef struct {
    f32 pos[3];
    u8 pad0C[0x40];
    f32 strength;
    u8 pad50[4];
    f32 timer;
    u8 pad58[0x1A];
    u8 index;
    s8 mode;
} EmitterBF94;

typedef struct {
    u8 pad00[9];
    u8 active;
    u8 pad0A[0xA];
    f32 step;
    u8 pad18[0x30];
    u8 activeByIndex[1];
} EmitterStateBF94;

typedef union {
    s32 word;
    u16 half[2];
} SavedStateBF94;

extern SavedStateBF94 D_8005EA0C;
extern EmitterStateBF94 gEffectState;
extern u8 gEmitterSoundActive;
extern void *gEmitterSounds[];
extern s32 gAltViewActive;
extern s16 D_216BDC[];

void *play_sound_at(EmitterBF94 *, s32, s16);
void stop_sound(void *);
s32 randomNext(void);
f32 randomOffset(f32);
f32 randomScaled(f32);
s32 func_80268E6C(s32, s32);
void place_at_camera_anchor(s32, f32 *);
void spawn_scatter_particle(f32 *, f32 *, f32, f32, s32);
void *spawn_glow_particle(EmitterBF94 *, f32, f32, u8, u8, u8);

void update_effect_emitter(EmitterBF94 *emitter) {
    f32 velocity[3];
    f32 pos[3];
    EmitterStateBF94 *state;
    void **sounds;
    void *sound;
    f32 input;
    f32 limit;
    f32 stopLimit;
    f32 timer;
    s32 mode;
    u32 i;
    u16 saved = D_8005EA0C.half[1];

    D_8005EA0C.word = -1;
    place_at_camera_anchor(emitter->index, emitter->pos);
    mode = emitter->mode;
    if (mode == 0)
        goto modeZero;
    if (mode == 1)
        goto modeOne;
    goto restore;

modeZero:
    state = &gEffectState;
    emitter->timer -= state->step;
    if (emitter->timer <= 0.0f)
        emitter->timer = 0.0f;
    timer = emitter->timer;
    limit = *(f32 *)0x215BE4;
    if (timer <= limit) {
        if (func_80268E6C(5, -100) == -100 || state->active == 1) {
            gEmitterSoundActive = 1;
            sounds = gEmitterSounds;
            if (sounds[emitter->index] == NULL) {
                sounds[emitter->index] = play_sound_at(emitter, 127, D_216BDC[0]);
            }
            emitter->timer = *(f32 *)0x215BE8;
        } else {
            gEmitterSoundActive = 0;
            sounds = gEmitterSounds;
            sound = sounds[emitter->index];
            if (sound != NULL) {
                stop_sound(sound);
                sounds[emitter->index] = NULL;
            }
            state->activeByIndex[emitter->index] = 0;
            emitter->timer = limit;
        }
    }
    if (gEmitterSoundActive == 0)
        goto restore;
    if (gAltViewActive == 0) {
        if (emitter->strength < *(f32 *)0x215BEC) {
            emitter->strength += *(f32 *)0x215BF0;
            input = randomScaled(*(f32 *)0x215BF4) + emitter->strength * *(f32 *)0x215BF8;
            velocity[0] = randomOffset(input);
            velocity[1] = randomOffset(input);
            velocity[2] = randomOffset(input);
            spawn_scatter_particle(emitter->pos, velocity, 0.99f, 5.0f, 2);
        } else {
            input = *(f32 *)0x215BFC;
            i = 0;
            do {
                velocity[0] = randomOffset(input);
                velocity[1] = randomOffset(input);
                velocity[2] = randomOffset(input);
                spawn_scatter_particle(emitter->pos, velocity, 0.9f, 15.0f, 2);
                i++;
            } while (i < 3);
            if (randomNext() % 10 >= 8) {
                velocity[0] = velocity[2] = 0.0f;
                velocity[1] = randomScaled(*(f32 *)0x215C00) + *(f32 *)0x215C04;
                input = *(f32 *)0x215C08;
                pos[0] = emitter->pos[0] + randomOffset(input);
                pos[1] = emitter->pos[1];
                pos[2] = emitter->pos[2] + randomOffset(input);
                spawn_scatter_particle(pos, velocity, 0.9f, 15.0f, 2);
            }
        }
    }
    spawn_glow_particle(emitter, 2.0f, emitter->strength * *(f32 *)0x215C0C, 0xFF, 0x96, 0);
    goto restore;

modeOne:
    if (emitter->strength > 0.0f)
        emitter->strength -= *(f32 *)0x215C10;
    state = &gEffectState;
    emitter->timer -= state->step;
    if (emitter->timer <= 0.0f)
        emitter->timer = 0.0f;
    sounds = gEmitterSounds;
    sound = sounds[emitter->index];
    if (sound != NULL) {
        stop_sound(sound);
        sounds[emitter->index] = NULL;
    }
    timer = emitter->timer;
    stopLimit = *(f32 *)0x215C14;
    if (timer <= stopLimit) {
        state->activeByIndex[emitter->index] = 0;
        emitter->timer = stopLimit;
        emitter->mode = 0;
    }

restore:
    D_8005EA0C.word = (s16)saved;
}

