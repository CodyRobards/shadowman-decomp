/* machine draft (m2c) for sn-n64-281 -G0 -mips3 -O2 -mgas -meb -mcpu=VR4300 -mhard-float -mfp64, tried by autopilot */
#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))
#define M2C_BITS_F32(expr) (m2c_bits = (u32)(expr), *(f32 *)&m2c_bits)
extern u32 m2c_bits;
#define M2C_PTR_FROM_F32(type, expr) ((type)(m2c_fbits = (expr), *(u32 *)&m2c_fbits))
extern f32 m2c_fbits;
#define M2C_ERROR(desc) (0)
#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif

s32 mem_block_alloc_zeroed(s32, M2C_UNK, M2C_UNK);           /* extern */
extern void *gCurrentLevel;

/**
 * Ensures the level's bit-mask buffer (gCurrentLevel +0x18, whose bit count
 * is the s16 at +0x20) exists: if it is still null, allocate (bits+7)/8
 * zeroed bytes for it, then fill every byte with 0xFF. Called from the
 * level loader (func_802CF620). The byte count is recomputed with the same
 * signed rounding before the fill loop, as in the original.
 */
void allocate_level_mask_buffer(void) {
    s16 bitCount;
    s16 bitCountAgain;
    s32 byteCount;
    s32 index;
    s32 byteCountAgain;
    u8 *bytePtr;

    if (M2C_FIELD(gCurrentLevel, s32 *, 0x18) == 0) {
        bitCount = M2C_FIELD(gCurrentLevel, s16 *, 0x20);
        byteCount = bitCount + 7;
        if (byteCount < 0) {
            byteCount = bitCount + 0xE;
        }
        M2C_FIELD(gCurrentLevel, s32 *, 0x18) = mem_block_alloc_zeroed(byteCount >> 3, 2, 0);
        index = 0;
for (;;)
{
        bitCountAgain = M2C_FIELD(gCurrentLevel, s16 *, 0x20);
        byteCountAgain = bitCountAgain + 7;
        if (byteCountAgain < 0) {
            byteCountAgain = bitCountAgain + 0xE;
        }
        if (index < (byteCountAgain >> 3)) {
            bytePtr = M2C_FIELD(gCurrentLevel, u8 **, 0x18) + index;
            index += 1;
            *bytePtr = 0xFF;
            continue;
        }
break;
}
    }
}
