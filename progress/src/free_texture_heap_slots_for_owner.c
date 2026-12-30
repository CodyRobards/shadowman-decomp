typedef struct { u16 id; s16 unk_02; s32 unk_04; } Entry8022FE7C;
extern Entry8022FE7C *gTextureHeapSlots;
extern u16 gTextureHeapSlotCount;

void free_texture_heap_slots_for_owner(s32 arg0) {
    u32 i;
    u32 j;
    u16 key;
    for (i = 0; i < gTextureHeapSlotCount; i++) {
        if (gTextureHeapSlots[i].unk_04 == arg0) {
            key = gTextureHeapSlots[i].id;
            for (j = i; j < gTextureHeapSlotCount; j++) {
                if (gTextureHeapSlots[j].id == key) {
                    gTextureHeapSlots[j].id = 0xFFFF;
                    gTextureHeapSlots[j].unk_02 = 0;
                }
            }
            return;
        }
    }
}

