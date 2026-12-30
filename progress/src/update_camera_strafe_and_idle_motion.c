extern f32 gStickXNeg[];
extern s32 gInputHeld;
extern s32 gActorSlots[];
extern f32 gFrameDelta;
extern char gCameraMotion[];
extern char gCamera[];
s32 start_motion();
s32 update_camera_ground_contact();
s32 camera_object_scan_is_clear();
s32 update_camera_underwater_motion();
/**
 * One camera mode's per-frame update. Unless the 0x40 input is held it starts motion 0xD (or 0xE when
 * the object scan finds something), the left/right inputs (4/8) strafe the camera by the frame delta
 * times the stick rates, and when both actor slots are empty it starts motion 0xC; it then runs the
 * ground-contact and underwater camera updates.
 */
void update_camera_strafe_and_idle_motion(void) {
    char *actorSlots;
    char *camera;
    if (!(gInputHeld & 0x40)) {
        if (camera_object_scan_is_clear() == 0) {
            start_motion(gCamera, gCameraMotion, 0xD, 0xA, 0x1E, 2);
        } else {
            start_motion(gCamera, gCameraMotion, 0xE, 0xA, 0x1E, 2);
        }
    }
    if (gInputHeld & 4) {
        camera = gCamera;
        *(f32 *)(camera + 0x1C) = *(f32 *)(camera + 0x1C) - gFrameDelta * gStickXNeg[0];
    } else if (gInputHeld & 8) {
        camera = gCamera;
        *(f32 *)(camera + 0x1C) = *(f32 *)(camera + 0x1C) + gFrameDelta * gStickXNeg[1];
    }
    actorSlots = (char*)gActorSlots;
    if (*(s32 *)(actorSlots + 0xC) == 0 && *(s32 *)(actorSlots + 0x1C) == 0) {
        start_motion(gCamera, gCameraMotion, 0xC, 0xA, 0x46, 2);
    }
    update_camera_ground_contact();
    update_camera_underwater_motion();
}
