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

s32 read_word(s32);       /* extern */

/**
 * Returns the length of archive entry entryIndex: the word at +4 of
 * the entry's 12-byte table record, read from the archive base
 * address stored in *archiveBase (e.g. &gMusicArchive) with
 * read_word, which handles both RAM and other-side (DMA) addresses.
 * Callers use the result as the allocation size for the entry.
 */
s32 asset_length(s32 *archiveBase, s32 entryIndex) {
    return read_word(*archiveBase + (entryIndex * 0xC) + 4);
}
