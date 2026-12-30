extern u32 gFrameCounter;
extern u8 *gTextureTable;
void free_texture_table_entry(void *a0);
void compact_texture_slots_once(void);

/**
 * evict_oldest_texture_entry - free one texture table entry's heap blocks.
 *
 * Called from the allocation retry loops when a texture allocation fails.
 * Scans all 0x76C entries (0x20 bytes each) for a resident entry with the
 * smallest last-used stamp (+0x1C, stamped from gFrameCounter when the
 * entry was loaded) below gFrameCounter + 0x1869F: in mode 0 residency is
 * the word at +4 having low bits 2, otherwise it is flags bit 1 at +6.
 * The chosen entry is released with free_texture_table_entry and the heap
 * compacted. In mode 1 a pinned entry (flags bit 0) has its pin cleared
 * around the release so its blocks can actually be freed, then restored.
 */
void evict_oldest_texture_entry(u32 mode)
{
    u8 *entry;
    u8 *oldestEntry;
    u32 bestv;
    u32 index;
    u32 stampLimit = gFrameCounter + 0x1869F;
    entry = gTextureTable;
    oldestEntry = NULL;
    if ((mode & 0xFF) == 0) {
        for (index = 0; index < 0x76C; index++) {
            if ((*(u32 *)(entry + 4) & 3) == 2) {
                u32 lastUsed = *(u32 *)(entry + 0x1C);
                if (lastUsed < stampLimit) { stampLimit = lastUsed; oldestEntry = entry; }
            }
            entry += 0x20;
        }
    } else {
        for (index = 0; index < 0x76C; index++) {
            if (*(u16 *)(entry + 6) & 2) {
                u32 lastUsed = *(u32 *)(entry + 0x1C);
                if (lastUsed < stampLimit) { stampLimit = lastUsed; oldestEntry = entry; }
            }
            entry += 0x20;
        }
    }
    if (oldestEntry != NULL) {
        if ((mode & 0xFF) == 1) {
            u16 flags = *(u16 *)(oldestEntry + 6);
            if (flags & 1) {
                *(u16 *)(oldestEntry + 6) = flags & 0xFFFE;
                free_texture_table_entry(oldestEntry);
                compact_texture_slots_once();
                *(u16 *)(oldestEntry + 6) |= 1;
                return;
            }
        }
        free_texture_table_entry(oldestEntry);
        compact_texture_slots_once();
    }
}
