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

s32 vformat();
extern char D_118728[];

/**
 * Formats the variadic arguments into buffer per the format string by calling vformat with routine
 * D_118728 as its output callback, NUL-terminates at buffer[length] when the result is non-negative,
 * and returns the character count (or vformat's negative result).
 */
s32 sprintf(s32 buffer, s32 format, ...) {
    char *__repair_ap;
    s32 length;

    __repair_ap = (char *) __builtin_next_arg(format);
    length = vformat(D_118728, buffer, format, __repair_ap);
    if (length >= 0) {
        *(s8 *)(buffer + length) = 0;
    }
    return length;
}

