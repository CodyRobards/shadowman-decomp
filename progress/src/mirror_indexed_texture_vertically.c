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

M2C_UNK copy_memory_bytes(s32, s32, u32);               /* extern */
extern s32 gTextureRollScratch;

/**
 * Mirrors an indexed (4bpp) texture vertically: the pixel data at entry+0xC is copied to
 * gTextureRollScratch, then each row (width>>1 bytes from the entry's width byte at +4, height rows
 * from +5) is copied back from the scratch in reverse order, so the image flips top-to-bottom. Called
 * by load_texture_bank for entry types 10/27, right after the horizontal mirror for 9/26.
 */
void mirror_indexed_texture_vertically(void *arg0) {
    u32 temp_lo;
    u32 temp_s1;
    u32 var_s0;
    u8 temp_v0;
    u32 temp_s4;

    temp_v0 = M2C_FIELD(arg0, u8 *, 5);
    temp_s1 = (u8) M2C_FIELD(arg0, u8 *, 4) >> 1;
    temp_lo = temp_s1 * temp_v0;
    temp_s4 = (temp_v0 - 1) * temp_s1;
    var_s0 = 0;
    copy_memory_bytes(gTextureRollScratch, M2C_FIELD(arg0, s32 *, 0xC), temp_lo);
    if (temp_lo != 0) {
        do {
            copy_memory_bytes(M2C_FIELD(arg0, s32 *, 0xC) + var_s0, gTextureRollScratch + (temp_s4 - var_s0), temp_s1);
            var_s0 += temp_s1;
        } while (var_s0 < temp_lo);
    }
}

