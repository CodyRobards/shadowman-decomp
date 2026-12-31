typedef struct { u16 id; u16 pad[3]; } Entry8022FFB8;
extern Entry8022FFB8 *gTextureHeapSlots;
extern u16 gTextureHeapSlotCount;

/**
 * Counts runs of free texture-heap slots (slot id 0xFFFF) in gTextureHeapSlots, stepping one slot past
 * each run. Used only to format heap statistics after a texture allocation has failed 100 eviction
 * retries in load_texture_entry_with_eviction_retries.
 */
u32 count_texture_heap_free_runs(void) {
    u32 slotIndex = 0;
    u32 freeRunCount = 0;

    while (slotIndex < gTextureHeapSlotCount) {
        while (slotIndex < gTextureHeapSlotCount && gTextureHeapSlots[slotIndex].id != 0xFFFF) {
            slotIndex++;
        }
        while (slotIndex < gTextureHeapSlotCount && gTextureHeapSlots[slotIndex].id == 0xFFFF) {
            slotIndex++;
        }
        slotIndex++;
        freeRunCount++;
    }
    return freeRunCount;
}

