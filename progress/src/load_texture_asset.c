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

s32 alloc_and_unpack_archive_entry(void *archive, s32 entryId); /* extern */

/**
 * Allocates and unpacks one archive entry (a texture) and returns the
 * unpacked buffer address. Thin pass-through to
 * alloc_and_unpack_archive_entry; the fading-sprite slideshow calls it
 * with the menu archive and the current entry's texture id.
 */
s32 load_texture_asset(void *archive, s32 entryId) {
    return alloc_and_unpack_archive_entry(archive, entryId);
}
