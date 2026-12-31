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

extern char gFlags[];

/**
 * Sets the given bit in the gFlags bit array: word flagIndex/32 (adjusted so negative indexes
 * floor-divide correctly), bit flagIndex%32, OR-ed into that word. Level and stage trigger code uses
 * it to record which global flags have fired.
 */
void set_flag(s32 flagIndex) {
    s32 *flagsWord;
    s32 wordIndex;
    s32 flagIndexCopy;
    s32 adjustedIndex;

    adjustedIndex = flagIndex;
    flagIndexCopy = adjustedIndex;
    if (flagIndexCopy < 0) {
        adjustedIndex = flagIndexCopy + 0x1F;
    }
    wordIndex = adjustedIndex >> 5;
    flagsWord = (wordIndex * 4) + gFlags;
    *flagsWord |= 1 << (flagIndexCopy - (wordIndex << 5));
}

