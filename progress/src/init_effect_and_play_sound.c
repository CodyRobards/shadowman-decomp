typedef struct {
    u8 pad00[0x1C];
    void *soundHandle;
    u8 pad20[0x34];
    EffectVec position;
    f32 phaseTimer;
} EffectSoundInitState;
extern s16 D_216C26;
void init_effect_lifetime(void *);
void *play_sound_at(EffectVec *, s32, s16);

/**
 * Effect init hook (called through a table): initialise the effect's
 * lifetime, reset its phase timer at +0x60 to zero, and play the
 * positional sound whose id is the ROM s16 at 0x216C26 at the effect's
 * position (+0x54), storing the returned sound handle at +0x1C.
 */
void init_effect_and_play_sound(EffectSoundInitState *effect) {
    init_effect_lifetime(effect);
    effect->phaseTimer = 0.0f;
    effect->soundHandle = play_sound_at(&effect->position, 0x7F, D_216C26);
}
