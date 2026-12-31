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

s16 decode_audio_block(void *block);                     /* extern */

/**
 * Attempts to decode one audio block. Returns 1 on success and 0 on
 * failure: decode_audio_block's 1/-1 result is inverted and shifted
 * so its sign bit becomes the boolean. Called through a pointer/table
 * (no direct callers in the ROM).
 */
u32 try_decode_audio_block(void *block) {
    return (u32) ~decode_audio_block(block) >> 31;
}
