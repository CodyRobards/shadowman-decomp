extern int gActorSlots[];
extern char gCameraMotion[];
extern char gCamera[];
s32 start_motion();

/**
 * Called through a table (no direct callers). If slot 0's current actor id (gActorSlots[1]) is 6, it
 * starts camera motion 0x10A in motion slot 0; otherwise, if slot 1's actor id (gActorSlots[5]) is 6,
 * it starts motion 0x10B in slot 1. Both start at frame 0xA with argument 0x28 on
 * gCamera/gCameraMotion.
 */
void maybe_start_camera_motion_for_actor6(void) {
    if (gActorSlots[1] == 6) {
        start_motion(gCamera, gCameraMotion, 0x10A, 0xA, 0x28, 0);
    } else if (gActorSlots[5] == 6) {
        start_motion(gCamera, gCameraMotion, 0x10B, 0xA, 0x28, 1);
    }
}

