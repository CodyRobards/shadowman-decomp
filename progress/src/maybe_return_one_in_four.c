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

s32 random_next();                                /* extern */

/**
 * Chance gate called through a table, like its siblings maybe_return_one_in_two/five/six: draws
 * random_next() and returns candidateValue when (random_next() & 3) == 0 (a 1-in-4 chance), otherwise
 * returns -1 for none.
 */
s16 maybe_return_one_in_four(s16 candidateValue) {

    if ((random_next() & 3) == 0) return candidateValue;
    return -1;
}

