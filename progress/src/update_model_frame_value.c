/**
 * Refreshes the model record's frame value at +0x18 before drawing: if the object's animation state
 * (obj+0x68) is present and its flags word at +0x10 has bit 1 set, it looks up the frame entry
 * (12-byte stride into the motion data at model+0x2C, indexed by a byte from the table at motion+4
 * offset by the animation state's first word) and, when bit 0 of the entry's flags byte at +2 is set,
 * copies the word at entry+8 into model+0x18; otherwise it copies the word at motion+8. Called by
 * draw_object_model and update_anim_entity.
 */
void update_model_frame_value(u8 *obj) {
    u8 *model;
    u8 *motionData;
    u8 *animState;
    u8 *frameEntry;
    u32 entryOffset;

    animState = *(u8 **)(obj + 0x68);
    if (animState != NULL && (*(s32 *)(*(u8 **)(animState + 0x10)) & 2)) {
        model = *(u8 **)(obj + 0x64);
        motionData = *(u8 **)(model + 0x2C);
        if (motionData != NULL) {
            entryOffset = *(u8 *)(*(u8 **)(motionData + 4) + *(s32 *)animState) * 12;
            frameEntry = (u8 *)(entryOffset + (u32)motionData);
            if (frameEntry[2] & 1) {
                *(s32 *)(model + 0x18) = *(s32 *)(frameEntry + 8);
                return;
            }
            *(s32 *)(model + 0x18) = *(s32 *)(motionData + 8);
        }
    }
}

