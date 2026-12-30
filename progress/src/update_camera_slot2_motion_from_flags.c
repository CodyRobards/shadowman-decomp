extern s32 gInputPressed;
extern s32 gActorSlots[];
extern s32 gCameraMotion;
extern s32 gCamera;
void start_motion(s32 *, s32 *, s32, s32, s32, s32);

/**
 * Chooses the camera's slot-2 motion from the pressed-input bit 0x80 and the two actor-slot flags
 * (gActorSlots[2] at +8, gActorSlots[6] at +0x18): pressing the button or the first flag being set
 * starts motion 0x59, while the second flag being clear starts motion 0x37. The checks run in sequence
 * and later ones win; start_motion ignores a request for the already-current motion, so this is safe
 * to run every frame.
 */
void update_camera_slot2_motion_from_flags(void) {
    if (gInputPressed & 0x80) {
        start_motion(&gCamera, &gCameraMotion, 0x59, 0xA, 0x28, 2);
    }
    if (gActorSlots[6] == 0) {
        start_motion(&gCamera, &gCameraMotion, 0x37, 0xA, 0x28, 2);
    }
    if (gActorSlots[2] != 0) {
        start_motion(&gCamera, &gCameraMotion, 0x59, 0xA, 0x28, 2);
    }
}

