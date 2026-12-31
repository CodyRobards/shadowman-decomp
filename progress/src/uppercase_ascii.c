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
 * Uppercases one character: if ch is a lowercase ASCII letter ('a'..'z', tested as the unsigned range
 * (ch - 'a') < 0x1A), subtracts 0x20 ('a'-'A') to convert it; otherwise returns ch unchanged. Used by
 * the case-insensitive string compare and text-entry parsing.
 */
s32 uppercase_ascii(s32 ch) {
    s32 result;

    result = ch;
    if ((u32) (result - 0x61) < 0x1AU) {
        result -= 0x20;
    }
    return result;
}

