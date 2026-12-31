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

/**
 * Returns ch minus 0x20 when ch is an ASCII uppercase letter ('A' to 'Z'), and ch unchanged otherwise.
 * sscanf_inner calls it on the current input character and compares the result with 'x' (for a 0x
 * prefix) and 'e' (for a float exponent), so lowercase x/e pass through unchanged.
 */
s32 uppercase_ascii_down_by_0x20(s32 ch) {
    s32 value;

    value = ch;
    if ((u32) (value - 0x41) < 0x1AU) {
        value -= 0x20;
    }
    return value;
}

