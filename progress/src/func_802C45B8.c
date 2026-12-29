extern s16 gCameraMotion[];
extern s8 gCamera[];
void start_motion(void *, void *, s32, s32, s32, s32);
void func_802C2CC0(void);
void func_802C2F30(void);
void update_camera_ground_contact(void);
void func_802C3BC0(void);
void func_802C413C(void);
s32 func_802C43C0(void);
void func_802CC190(void);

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
    func_802C2CC0();
    func_802C3BC0();
    func_802C2F30();
    func_802C413C();
    update_camera_ground_contact();
    func_802CC190();
}

