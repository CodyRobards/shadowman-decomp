extern s16 gCameraMotion[];
extern s8 gCamera[];
void start_motion(void *, void *, s32, s32, s32, s32);
void update_camera_action_motion(void);
void start_camera_held_motion(void);
void update_camera_ground_contact(void);
void start_camera_button_motions(void);
void update_camera_contact_motion(void);
s32 func_802C43C0(void);
void update_camera_underwater_motion(void);

void func_802C45B8(void) {
    if (gCameraMotion[0] != -1 && (((u16 *)((s8 *)*(s32 *)&gCameraMotion[0x18] + gCameraMotion[0] * 0x38))[2] & 2)) {
        start_motion(gCamera, gCameraMotion, 0x5E, 0xA, 0x28, 2);
    }
    if (gCameraMotion[1] != -1 && (((u16 *)((s8 *)*(s32 *)&gCameraMotion[0x18] + gCameraMotion[1] * 0x38))[2] & 2)) {
        start_motion(gCamera, gCameraMotion, 0x5E, 0xA, 0x28, 2);
    }
    if (gCameraMotion[0x17] >= 0xC9 && func_802C43C0() != 0) {
        start_motion(gCamera, gCameraMotion, 1, 0xA, 0x96, 2);
    }
    update_camera_action_motion();
    start_camera_button_motions();
    start_camera_held_motion();
    update_camera_contact_motion();
    update_camera_ground_contact();
    update_camera_underwater_motion();
}

