typedef struct { u16 id; s16 unk_02; s32 owner; } TextureHeapSlot;
extern TextureHeapSlot *gTextureHeapSlots;
extern u16 gTextureHeapSlotCount;

/**
 * Frees the texture-heap slots belonging to an owner: finds the first slot
 * owned by `owner`, takes its texture id, then invalidates every slot from
 * there on with that same id (id set to 0xFFFF, field at +2 cleared).
 * Does nothing if no slot matches the owner.
 */
void free_texture_heap_slots_for_owner(s32 owner) {
    u32 i;
    u32 j;
    u16 key;

    for (i = 0; i < gTextureHeapSlotCount; i++) {
        if (gTextureHeapSlots[i].owner == owner) {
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
