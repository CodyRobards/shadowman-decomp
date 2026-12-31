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

M2C_UNK alloc_display_list(s32);                         /* extern */

/**
 * Bump-allocates size_bytes (rounded up to a multiple of 16 bytes) from the
 * current frame's display-list buffer and returns the allocated address
 * (0 if the buffer cannot fit it). The byte size is converted to 8-byte
 * display-list units as ((size_bytes + 0xF) >> 4) * 2 for alloc_display_list.
 * Callers such as alloc_sprite_record and apply_spot_light read the result.
 */
s32 alloc_buffer(s32 size_bytes) {
    return alloc_display_list(((u32) (size_bytes + 0xF) >> 4) * 2);
}
