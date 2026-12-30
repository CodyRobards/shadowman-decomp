extern void start_motion(s32 *, s32 *, s32, s32, s32, s32);
void update_camera_ground_contact(void);
void func_802C382C(void);
void pan_camera_with_stick(f32);
void update_camera_yaw_to_aim_target(void);
void update_camera_underwater_motion(void);
extern s32 gInputHeld;
extern s32 gInputPressed;
extern f32 D_8003AFF8;
extern s32 gCameraButton80Latch;
extern s32 gCameraMotion;
extern s16 D_80075522;
extern s32 gCamera;

void func_802C4D0C(void) {
    if ((gInputHeld & 0x24) != 0x24) {
        if (!(gInputHeld & 0x800000)) {
            start_motion(&gCamera, &gCameraMotion, 0, 0xA, 0x2D, 2);
        }
    }
    if (gInputHeld & 1) {
        start_motion(&gCamera, &gCameraMotion, 0x62, 0xA, 0x2D, 2);
    }
    if (gInputHeld & 2) {
        D_8003AFF8 = *(f32 *)0x218470;
    }
    if ((*(volatile s32 *)&gInputHeld & 0x80) && (gCameraButton80Latch == 0)) {
        gCameraButton80Latch = 1;
        start_motion(&gCamera, &gCameraMotion, 0x94, 0xA, 0x2D, 2);
    }
    update_camera_yaw_to_aim_target();
    pan_camera_with_stick(*(f32 *)0x218474);
    if (gInputPressed & 0x40) {
        start_motion(&gCamera, &gCameraMotion, 0x99, 0xA, 0x2D, 2);
    }
    update_camera_ground_contact();
    if (D_80075522 == 0) {
        update_camera_underwater_motion();
    }
    func_802C382C();
}

