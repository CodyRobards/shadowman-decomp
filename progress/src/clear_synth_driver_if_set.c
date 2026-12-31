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

M2C_UNK clear_s32_at_pointer();                            /* extern */
extern s32 gSynthDriver;

/**
 * Clears the synth-driver state word (gSynthDriver) when it is set: if the word is nonzero, it calls
 * the one-line helper clear_s32_at_pointer to zero through a pointer and then stores zero to the word
 * again. The helper is called with no argument, relying on the caller having passed &gSynthDriver in
 * $a0 (the same address this function keeps in a saved register); written out, that call is
 * clear_s32_at_pointer(&gSynthDriver). Called through a table, with no direct callers known.
 */
void clear_synth_driver_if_set(void) {
    s32 *synthDriverWord;
    synthDriverWord = &gSynthDriver;
    if ((*synthDriverWord) != 0) {
        clear_s32_at_pointer();
        (*synthDriverWord) = 0;
    }
}

