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

M2C_UNK load_sound_by_name(s32, void *, s32, s32);       /* extern */

/**
 * Plays the sound named by one script step and returns the next step. Calls load_sound_by_name with
 * the word at step+4, the sound name at step+8, and the words at step+0x108 and step+0x10C (the
 * callee's matched definition uses only its first two arguments), then returns step+0x110. Called
 * through a dispatch table like the neighbouring script-step handlers, with no direct callers.
 */
void *load_sound_from_script_step(void *step) {
    load_sound_by_name(M2C_FIELD(step, s32 *, 4), step + 8, M2C_FIELD(step, s32 *, 0x108), M2C_FIELD(step, s32 *, 0x10C));
    return step + 0x110;
}

