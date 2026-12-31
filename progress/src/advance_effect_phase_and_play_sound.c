/* machine draft (m2c) for gcc-2.7.2-kmc -G0 -mips3 -mgp32 -mfp32 -O2, tried by autopilot */
#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))
#define M2C_ERROR(desc) (0)
#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif

typedef struct {
    u8 pad00[0x54];
    f32 position[3];
    u8 pad60[0x28];
    f32 phase;
} GlowEffectObject;

void play_sound_by_index(void *effect, s32 soundIndex); /* extern */
void init_effect_lifetime(void *effect); /* extern */
extern f32 D_80036DB0;

/**
 * Initialises the effect's lifetime fields, advances the shared phase
 * counter D_80036DB0 by the ROM step at 0x216860 and stamps the new
 * phase into the effect at +0x88, then plays sound 0x24 for the effect.
 */
void advance_effect_phase_and_play_sound(GlowEffectObject *effect) {
    f32 phase;

    init_effect_lifetime(effect);
    phase = D_80036DB0 + *(f32 *)0x216860;
    D_80036DB0 = phase;
    effect->phase = phase;
    play_sound_by_index(effect, 0x24);
}
