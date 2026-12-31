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

void set_flag(s32);                     /* extern */
s32 flag_is_set(s32);                         /* extern */

/**
 * One-shot latch for global flag 0x7F: if it is not set yet, set it and
 * return 1; otherwise return 0. Same shape as set_flag_9d_once; callers
 * guard one-time trigger effects.
 */
s32 set_flag_7f_once(void) {
    if (flag_is_set(0x7F) == 0) {
        set_flag(0x7F);
        return 1;
    }
    return 0;
}
