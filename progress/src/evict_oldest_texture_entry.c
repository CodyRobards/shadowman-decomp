extern u32 gFrameCounter;
extern u8 *gTextureTable;
void free_texture_table_entry(void *a0);
void compact_texture_slots_once(void);

void evict_oldest_texture_entry(u32 arg0)
{
    u8 *p;
    u8 *best;
    u32 bestv;
    u32 i;
    u32 limit = gFrameCounter + 0x1869F;
    p = gTextureTable;
    best = NULL;
    if ((arg0 & 0xFF) == 0) {
        for (i = 0; i < 0x76C; i++) {
            if ((*(u32 *)(p + 4) & 3) == 2) {
                u32 v = *(u32 *)(p + 0x1C);
                if (v < limit) { limit = v; best = p; }
            }
            p += 0x20;
        }
    } else {
        for (i = 0; i < 0x76C; i++) {
            if (*(u16 *)(p + 6) & 2) {
                u32 v = *(u32 *)(p + 0x1C);
                if (v < limit) { limit = v; best = p; }
            }
            p += 0x20;
        }
    }
    if (best != NULL) {
        if ((arg0 & 0xFF) == 1) {
            u16 f = *(u16 *)(best + 6);
            if (f & 1) {
                *(u16 *)(best + 6) = f & 0xFFFE;
                free_texture_table_entry(best);
                compact_texture_slots_once();
                *(u16 *)(best + 6) |= 1;
                return;
            }
        }
        free_texture_table_entry(best);
        compact_texture_slots_once();
    }
}
