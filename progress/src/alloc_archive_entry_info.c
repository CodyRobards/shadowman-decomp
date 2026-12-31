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

void *alloc_zeroed_block(M2C_UNK, M2C_UNK, M2C_UNK *);   /* extern */
s32 read_word(s32);                             /* extern */
M2C_UNK build_entry_chunk_table(s32 *, s32, void *);          /* extern */
extern M2C_UNK D_100560;
extern M2C_UNK D_10056C;

/**
 * Allocates a zeroed 0x2C archive-entry info block, stores the entry's size word and flags (3) plus
 * freshly allocated work buffers (two 0x4200-byte and one 0x314-byte), builds the entry's chunk table,
 * and returns the block as an integer handle.
 */
s32 alloc_archive_entry_info(s32 *archive, s32 entry_index) {
    void *entry;

    entry = alloc_zeroed_block(0x2C, 3, NULL);
    M2C_FIELD(entry, s32 *, 8) = read_word(*archive + (entry_index * 0xC) + 4);
    M2C_FIELD(entry, s32 *, 0xC) = 3;
    M2C_FIELD(entry, s32 *, 4) = 0;
    M2C_FIELD(entry, void **, 0x1C) = alloc_zeroed_block(0x4200, 5, &D_10056C);
    M2C_FIELD(entry, void **, 0x20) = alloc_zeroed_block(0x4200, 5, &D_10056C);
    M2C_FIELD(entry, void **, 0x28) = alloc_zeroed_block(0x314, 4, &D_100560);
    M2C_FIELD(entry, s32 *, 0x24) = -1;
    M2C_FIELD(entry, s32 *, 0x18) = 0;
    build_entry_chunk_table(archive, entry_index, entry);
    return (s32) entry;
}

