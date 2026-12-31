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

extern s32 sound_effect_suppression_active(void);
extern void set_flag(s32 flagIndex);
extern s32 flag_is_set(s32 flagIndex);

/**
 * Sets global flag 0x2B, but only once and only while sound/effects are
 * not suppressed: if either check fails the flag is left alone so a later
 * call can still set it. (What flag 0x2B gates in the game is not yet
 * pinned down; no direct caller is known -- it is reached through a table.)
 */
void set_flag_43_if_sound_not_suppressed(void) {
    if ((sound_effect_suppression_active() == 0) && (flag_is_set(0x2B) == 0)) {
        set_flag(0x2B);
    }
}
