typedef struct { int a, b, c; } V3;
extern V3 gSavedCameraPos;
extern struct { char pad[0x24]; V3 v; } gCamera;
s32 start_screen_fade();
s32 start_level_entry();
extern s8 gAreaId;

/**
 * Begins entering the current area: starts a screen fade, restores the camera position from
 * gSavedCameraPos (saved by check_and_start_level_entry when an entry was chosen earlier), and starts
 * the level entry for gAreaId. Reached through a table, not called directly.
 */
void restore_camera_and_start_level_entry(void) {
    start_screen_fade(1, 0x20, 0, 0, 0);
    gCamera.v = gSavedCameraPos;
    start_level_entry(gAreaId);
}

