extern u8 gButtonCodeToggleFlags;

s32 current_menu_item_is_valid(void *arg0) {
    void *temp_a1;

    temp_a1 = *(void **)((s8 *)arg0 + 8);
    if (temp_a1 == NULL) {
        return 0;
    }
    if (*(s8 *)((s8 *)arg0 + 0x15) != -1) {
        return 0;
    }
    if (*(u16 *)((s8 *)temp_a1 + 0x1E) & 0x100) {
        if (gButtonCodeToggleFlags == 0) {
            return 0;
        }
    }
    return 1;
}

