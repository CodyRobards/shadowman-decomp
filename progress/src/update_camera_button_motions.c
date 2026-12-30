typedef struct {
    char pad0[0xA];
    s16 unkA;
} S80075518;

s32 start_motion();
void update_camera_ground_contact();
void func_802C382C();
void pan_camera_with_stick(f32);
void update_camera_yaw_to_aim_target();
void update_camera_underwater_motion();
extern s32 gInputHeld;
extern s32 gInputPressed;
extern f32 D_8003B030;
extern s32 gCameraButton80Latch;
extern S80075518 gCameraMotion;
extern char gCamera[];

void update_camera_button_motions(void) {
    s32 flags = gInputHeld;

    if ((flags & 0x28) != 0x28 && !(flags & 0x01000000)) {
        start_motion(gCamera, &gCameraMotion, 0, 0xA, 0x2D, 2);
    }
    if (*(volatile s32 *)&gInputHeld & 1) {
        start_motion(gCamera, &gCameraMotion, 0x63, 0xA, 0x2D, 2);
    }
    if (*(volatile s32 *)&gInputHeld & 2) {
        D_8003B030 = *(f32 *)0x218478;
    }
    if (*(volatile s32 *)&gInputHeld & 0x80) {
        if (gCameraButton80Latch == 0) {
            gCameraButton80Latch = 1;
            start_motion(gCamera, &gCameraMotion, 0x98, 0xA, 0x2D, 2);
        }
    }
    if (gInputPressed & 0x40) {
        start_motion(gCamera, &gCameraMotion, 0x9C, 0xA, 0x2D, 2);
    }
    pan_camera_with_stick(*(f32 *)0x21847C);
    update_camera_yaw_to_aim_target();
    update_camera_ground_contact();
    if (gCameraMotion.unkA == 0) {
        update_camera_underwater_motion();
    }
    func_802C382C();
}

