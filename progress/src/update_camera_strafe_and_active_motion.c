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

void update_camera_strafe_and_active_motion(void) {
    char *q;
    char *s;
    if (!(gInputHeld & 0x40)) {
        if (camera_object_scan_is_clear() == 0) {
            start_motion(gCamera, gCameraMotion, 0xD, 0xA, 0, 2);
        } else {
            start_motion(gCamera, gCameraMotion, 0xE, 0xA, 0, 2);
        }
    }
    if (gInputHeld & 4) {
        s = gCamera;
        *(f32 *)(s + 0x1C) = *(f32 *)(s + 0x1C) - gFrameDelta * gStickXNeg[0];
    } else if (gInputHeld & 8) {
        s = gCamera;
        *(f32 *)(s + 0x1C) = *(f32 *)(s + 0x1C) + gFrameDelta * gStickXNeg[1];
    }
    q = gActorSlots;
    if (*(s32 *)(q + 0xC) != 0 || *(s32 *)(q + 0x1C) != 0) {
        start_motion(gCamera, gCameraMotion, 0x61, 0xA, 0x28, 2);
    }
    update_camera_ground_contact();
    update_camera_underwater_motion();
}
