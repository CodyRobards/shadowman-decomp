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

s32 alloc_buffer(s32 size_bytes);                     /* extern */

/**
 * Allocates the 64 bytes (0x40) for one 4x4 fixed-point matrix from the
 * current frame's display-list buffer and returns its address (0 if the
 * buffer cannot fit it). Renderers that build a float matrix call this,
 * then fill the result via convert_float_matrix_to_fixed.
 */
s32 alloc_fixed_matrix(void) {
    return alloc_buffer(0x40);
}
