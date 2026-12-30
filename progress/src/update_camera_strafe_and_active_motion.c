extern f32 gStickXNeg[];
extern s32 gInputHeld;
extern char gActorSlots[];
extern f32 gFrameDelta;
extern char gCameraMotion[];
extern char gCamera[];
s32 start_motion();
s32 update_camera_ground_contact();
s32 camera_object_scan_is_clear();
s32 func_802C6FA8();
s32 update_camera_underwater_motion();

/**
 * One camera mode's per-frame update, sibling of update_camera_strafe_and_idle_motion. Unless the 0x40
 * input is held it starts motion 0xD (or 0xE when the object scan finds something) with duration 0,
 * the left/right inputs (4/8) strafe the camera by the frame delta times the stick rates, and when
 * either actor slot is occupied it starts motion 0x61; it then runs the ground-contact and underwater
 * camera updates.
 */
void update_camera_strafe_and_active_motion(void) {
    char *actorSlots;
    char *camera;
    if (!(gInputHeld & 0x40)) {
        if (camera_object_scan_is_clear() == 0) {
            start_motion(gCamera, gCameraMotion, 0xD, 0xA, 0, 2);
        } else {
            start_motion(gCamera, gCameraMotion, 0xE, 0xA, 0, 2);
        }
    }
    if (gInputHeld & 4) {
        camera = gCamera;
        *(f32 *)(camera + 0x1C) = *(f32 *)(camera + 0x1C) - gFrameDelta * gStickXNeg[0];
    } else if (gInputHeld & 8) {
        camera = gCamera;
        *(f32 *)(camera + 0x1C) = *(f32 *)(camera + 0x1C) + gFrameDelta * gStickXNeg[1];
    }
    actorSlots = gActorSlots;
    if (*(s32 *)(actorSlots + 0xC) != 0 || *(s32 *)(actorSlots + 0x1C) != 0) {
        start_motion(gCamera, gCameraMotion, 0x61, 0xA, 0x28, 2);
    }
    update_camera_ground_contact();
    update_camera_underwater_motion();
}
