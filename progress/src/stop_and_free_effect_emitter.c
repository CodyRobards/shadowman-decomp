typedef struct {
    f32 pos[3];
    u8 pad0C[0x40];
    f32 strength;
    f32 field50;
    f32 timer;
    u8 pad58[0x1A];
    u8 slot;
    s8 mode;
} EffectEmitterStop;

typedef struct {
    u8 pad00[0x38];
    void *emitterBySlot[4];
    u8 slotActive[4];
} EffectEmitterState;

void stop_sound(void *);
void free_effect_emitter_if_expired(EffectEmitterStop *);
extern void *gEmitterSounds[];
extern EffectEmitterState gEffectState;

/**
 * Tears down an effect emitter whose timer (+0x54) has expired: stops
 * and clears its slot's looping sound in gEmitterSounds, clears the
 * effect state's per-slot active flag (+0x48) and emitter pointer
 * (+0x38), zeroes the emitter's +0x50 field and timer, then hands it
 * to free_effect_emitter_if_expired, which frees its owned block and
 * returns it to the free list. The slot byte is at emitter+0x72.
 */
void stop_and_free_effect_emitter(EffectEmitterStop *emitter) {
    void *sound;
    EffectEmitterState *state;

    if (emitter->timer <= 0.0f) {
        sound = gEmitterSounds[emitter->slot];
        if (sound != NULL) {
            stop_sound(sound);
            gEmitterSounds[emitter->slot] = NULL;
        }
        state = &gEffectState;
        state->slotActive[emitter->slot] = 0;
        state->emitterBySlot[emitter->slot] = NULL;
        emitter->field50 = 0.0f;
        emitter->timer = 0.0f;
        free_effect_emitter_if_expired(emitter);
    }
}
