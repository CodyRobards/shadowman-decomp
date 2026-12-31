typedef struct {
    u16 word;
    u8 pad02[6];
} TextureHeapSlot;

extern TextureHeapSlot *gTextureHeapSlots;
extern u16 gTextureHeapSlotCount;

/**
 * Count texture heap slots in scaled (count << 8) units, walking the
 * 8-byte slots backwards from the last one. Mode 0 counts free slots
 * (first word 0xFFFF); mode 1 counts in-use locked slots (word set and
 * not 0xFFFF, with bit 0x8000). The goto/do-while(0) shapes are kept for
 * the original code layout.
 */
s32 count_texture_heap_slots_scaled(s32 mode) {
    s32 count = 0;
    s32 remaining;
    TextureHeapSlot *slot;

    if (!(mode & 0xFF)) {
        remaining = gTextureHeapSlotCount;
        remaining -= 1;
        if (remaining != 0) {
            slot = (TextureHeapSlot *)(uintptr_t)(remaining * 8 + (uintptr_t)gTextureHeapSlots);
            do {
                if (slot->word == 0xFFFF) {
                    count += 1;
                }
                slot--;
                remaining--;
            } while (remaining != 0);
        }
        goto done;
    }
    remaining = gTextureHeapSlotCount;
    remaining -= 1;
    if (remaining != 0) {
        slot = (TextureHeapSlot *)(uintptr_t)(remaining * 8 + (uintptr_t)gTextureHeapSlots);
        do {
            if (slot->word != 0xFFFF && (slot->word & 0x8000)) {
                do { count += 1; } while (0);
            }
            slot--;
            remaining--;
        } while (remaining != 0);
    }
done:
    return count << 8;
}
