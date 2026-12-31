extern u8 D_8002E088[];

/**
 * Assigns draw order to the ten frame records (stride 0x12) in the table reached via entry+8 -> +0x64
 * -> +0x14: in the permuted order given by D_8002E088[i], byte +2 of record i gets orderIndex+10
 * before the start index (u16 at entry+0x14 minus 0xB0) and orderIndex from there on, so ordering
 * begins at the current frame. Called by update_actor right before draw_object_model.
 */
void set_rotated_frame_draw_order(void *entry) {
    s32 orderBase;
    u32 orderIndex;
    u32 startIndex;
    u8 *frameTable;
    orderBase = 0xA;
    startIndex = (u16)(*(u16 *)((u8 *)entry + 0x14) - 0xB0);
    frameTable = *(u8 **)(*(u8 **)(*(u8 **)((u8 *)entry + 8) + 0x64) + 0x14);
    for (orderIndex = 0; orderIndex < 0xA; orderIndex++) {
        if (orderIndex == startIndex) {
            orderBase = 0;
        }
        frameTable[D_8002E088[orderIndex] * 0x12 + 2] = orderBase + orderIndex;
    }
}

