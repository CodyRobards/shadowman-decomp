extern s32 gInputPressed;
extern s32 gCameraMotion;
extern s32 gCamera;
extern s32 gActorSlots[];
void start_motion(s32 *, s32 *, s32, s32, s32, s32);

/**
 * Picks the camera's slot-2 motion for this frame (start frame 0xA,
 * blend parameter 0x28, slot 2): motion 0x5A when input bit 0x80 was
 * just pressed, motion 0x37 when actor slot 0's flag word
 * (gActorSlots[2]) is clear, or motion 0x5A again when actor slot 1's
 * flag word (gActorSlots[6]) is set. Motion ids are unnamed in the
 * camera motion table. Dispatched indirectly (no direct callers).
 */
void update_camera_motion_selection(void) {
    if (gInputPressed & 0x80) {
        start_motion(&gCamera, &gCameraMotion, 0x5A, 0xA, 0x28, 2);
    }
    if (gActorSlots[2] == 0) {
        start_motion(&gCamera, &gCameraMotion, 0x37, 0xA, 0x28, 2);
    }
    if (gActorSlots[6] != 0) {
        start_motion(&gCamera, &gCameraMotion, 0x5A, 0xA, 0x28, 2);
    }
}
