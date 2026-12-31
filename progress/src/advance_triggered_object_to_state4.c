void activate_first_entry_of_type(s32);
void play_camera_sound_effect_7(void);
void set_flag(s32);

/**
 * Triggered-object handler reached through a table: placed object -> object at +8 -> state at +0x6C.
 * When that state is 3, a placed object whose id at +0x14 is 0x160 activates the first entry of type
 * 0x1E, and any other id plays sound 0xD0 at the camera. It then sets flag (state word at +0xC) +
 * 0x77, sets bit 0x400 in the linked object's flags at +0x7E, sets the linked object's field at +0x78
 * to 1, and advances the state to 4.
 */
void advance_triggered_object_to_state4(void *placedObj) {
    void *linkedState;
    void *linkedObject;

    linkedState = *(void **)(*(char **)((char *)placedObj + 8) + 0x6C);
    if (*(s32 *)linkedState == 3) {
        if (*(s16 *)((char *)placedObj + 0x14) == 0x160) {
            activate_first_entry_of_type(0x1E);
        } else {
            play_camera_sound_effect_7();
        }
        set_flag(*(s32 *)((char *)linkedState + 0xC) + 0x77);
        linkedObject = *(void **)((char *)linkedState + 0x14);
        *(u16 *)((char *)linkedObject + 0x7E) |= 0x400;
        *(s16 *)(*(char **)((char *)linkedState + 0x14) + 0x78) = 1;
        *(s32 *)linkedState = 4;
    }
}

