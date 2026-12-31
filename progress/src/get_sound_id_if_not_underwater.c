extern s32 gUnderwater;

/**
 * Returns sound id 0x1DB, or -1 (play nothing) while the player/camera is underwater.
 */
s32 get_sound_id_if_not_underwater(void) {
    if (gUnderwater != 0) {
        return -1;
    }
    return 0x1DB;
}
