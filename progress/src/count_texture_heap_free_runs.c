typedef struct { u16 id; u16 pad[3]; } Entry8022FFB8;
extern Entry8022FFB8 *gTextureHeapSlots;
extern u16 gTextureHeapSlotCount;

u32 count_texture_heap_free_runs(void) {
    u32 i = 0;
    u32 count = 0;

    while (i < gTextureHeapSlotCount) {
        while (i < gTextureHeapSlotCount && gTextureHeapSlots[i].id != 0xFFFF) {
            i++;
        }
        while (i < gTextureHeapSlotCount && gTextureHeapSlots[i].id == 0xFFFF) {
            i++;
        }
        i++;
        count++;
    }
    return count;
}

