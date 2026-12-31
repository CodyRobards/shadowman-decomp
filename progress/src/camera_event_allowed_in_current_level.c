extern s32 gLevelId;
s32 flag_is_set(s32);
/**
 * Returns whether camera event effects may run in the current level: in levels 0xC and 0xE they first
 * require progress flags 0x63 and 0x64 respectively; every other level is allowed. Callers gate the
 * camera yaw snap and camera event effect spawns on this (after input bit 8).
 */
s32 camera_event_allowed_in_current_level(void) {
    switch (gLevelId) {
    case 0xC:
        return flag_is_set(0x63);
    case 0xE:
        return flag_is_set(0x64);
    }
    return 1;
}

