/* identical to func_802A3D48 in Armorines Project S. (local match library) (matched), with its names changed by decompdecomp */
/* Partial candidate from function #42949673429 in project #10; rechecked locally. */
/* machine draft (m2c) for sn-n64-281 -G0 -mips3 -O2 -mgas -meb -mcpu=VR4300 -mhard-float -mfp64, tried by autopilot */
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
 * Finds the first occurrence of ch (masked to a byte) in the NUL-terminated string str and returns a
 * pointer to it, or NULL if ch is not found before the terminator. The goto loop shape is kept because
 * it is what reproduces the original instruction schedule.
 */
u8 *str_chr(u8 *str, s32 ch) {
    s32 targetChar;
    u8 *cursor;
    u8 currentChar;

    cursor = str;
    currentChar = *cursor;
    targetChar = ch & 0xFF;
    if (currentChar != targetChar) {
loop_1:
        cursor += 1;
        if (currentChar == 0) {
            return NULL;
        }
        currentChar = *cursor;
        if (currentChar == targetChar) {
            /* Duplicate return node #4. Try simplifying control flow for better match */
            return cursor;
        }
        do { goto loop_1; } while (0);
    }
    return cursor;
}
