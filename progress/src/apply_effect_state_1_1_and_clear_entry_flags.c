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

extern s32 D_80075F50;
extern M2C_UNK gEffectState;

/**
 * Sets the effect-state bytes at +0x8C and +0x8D to 1 and clears the flag word D_80075F50.
 * init_game_mode case 3 performs this same trio before selecting its view, so this is likely the
 * corresponding mode-3 entry helper; called through a table with no direct callers known.
 */
void apply_effect_state_1_1_and_clear_entry_flags(void) {
    M2C_UNK *effectState;
    effectState = &gEffectState;
    M2C_FIELD(effectState, s8 *, 0x8C) = 1;
    M2C_FIELD(effectState, s8 *, 0x8D) = 1;
    D_80075F50 = 0;
}

