extern s32 gLevelId;
s32 flag_is_set(s32);
s32 camera_event_allowed_in_current_level(void) {
    switch (gLevelId) {
    case 0xC:
        return flag_is_set(0x63);
    case 0xE:
        return flag_is_set(0x64);
    }
    return 1;
}

