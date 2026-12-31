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

extern s32 gCurrentModelColor;

/**
 * Packs the four channel bytes into gCurrentModelColor as an RGBA word (red in the top byte, alpha in
 * the low byte). apply_model_color later copies this word into every vertex of the next model drawn,
 * so effects call this first to tint particles and models.
 */
void set_model_color(s32 alpha, s32 red, s32 green, s32 blue) {
    gCurrentModelColor = (red << 0x18) | ((green & 0xFF) << 0x10) | ((blue & 0xFF) << 8) | (alpha & 0xFF);
}

