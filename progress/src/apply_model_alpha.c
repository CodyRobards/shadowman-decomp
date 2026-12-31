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
 * Applies an 8-bit alpha (the draw object's alpha byte at +0x70, passed by draw_object) to a model:
 * for each of the model's color entries (table at model+0x28, count at model+0x3A, entries 8 bytes
 * apart), byte +7 of the entry, the alpha byte of its +4 color word, is set to alpha. The alpha
 * counterpart of apply_model_color, which rewrites the whole +4 color word.
 */
void apply_model_alpha(void *model, s8 alpha) {
    u32 colorIndex;

    colorIndex = 0;
    if (M2C_FIELD(model, u16 *, 0x3A) != 0) {
        do {
            M2C_FIELD(((colorIndex * 8) + (uintptr_t) M2C_FIELD(model, s32 *, 0x28)), s8 *, 7) = alpha;
            colorIndex += 1;
        } while (colorIndex < (u16) M2C_FIELD(model, u16 *, 0x3A));
    }
}

