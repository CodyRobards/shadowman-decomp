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
 * Copies one line of text from source to dest, stopping at the first newline (0xA), carriage return
 * (0x0D) or NUL, and NUL-terminates dest. Returns the source pointer advanced past the copied line
 * (past a newline/CR terminator), which draw_scrolling_text uses as its next-line cursor.
 */
u8 *copy_text_line(u8 *dest, u8 *source) {
    u8 currentByte;
    u8 *destPos;
    u8 *sourcePos;
    u8 currentChar;

    destPos = dest;
    sourcePos = source;
    do { currentChar = *sourcePos; } while (0);
    if (currentChar != 0) {
        for (;;) {
            do { currentByte = currentChar & 0xFF; } while (0);
            sourcePos += 1;
            if ((currentByte != 0xA)) {
                if ((currentByte != 0xD)) {
                    *destPos = currentChar;
                    do { do { do { currentChar = *sourcePos; } while (0); } while (0); } while (0);
                    destPos += 1;
                    if (currentChar != 0) {
                        continue;
                    }
                }
            }
            break;
        }
    }
    *destPos = 0;
    return sourcePos;
}


