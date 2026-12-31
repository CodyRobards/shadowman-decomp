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

s32 flag_is_set(M2C_UNK);                         /* extern */

/**
 * Returns 1 when global flag 0x6C is clear (flag_is_set(0x6C) == 0), else 0.
 * One of a run of small table-called flag-clear predicates; the next
 * functions test flags 0x6D and 0x6E the same way. What flag 0x6C means
 * in game terms is not yet known.
 */
s32 is_flag_6c_clear(void) {
    return flag_is_set(0x6C) == 0;
}
