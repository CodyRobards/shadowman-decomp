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

M2C_UNK set_flag(M2C_UNK);                     /* extern */
s32 flag_is_set(M2C_UNK);                         /* extern */

/**
 * One-shot trigger for global flag 0x6F: the first call sets the flag with set_flag(0x6F) and returns
 * 1, and every later call returns 0 because flag_is_set(0x6F) is now true. Small table-called
 * predicate like its neighbour trigger_flag_a3_once; what flag 0x6F represents in game terms is not
 * yet known.
 */
s32 trigger_flag_6f_once(void) {

    if (flag_is_set(0x6F) == 0) {
        set_flag(0x6F);
        return 1;
    }
    return 0;
}

