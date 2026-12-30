extern s32 gInputHeld;
extern s32 gMotionAccum;
extern f32 D_80030E48;
extern f32 D_800458A8;
extern s32 gFrameTicks;
extern char gContacts[];
extern char gCameraMotion[];
extern char gCamera[];
s32 start_motion();
s32 update_camera_axis_speeds_from_input();
s32 func_802C744C();
void trigger_camera_contact_motion(void) {
    char *a;
    char *c;
    a = gCameraMotion;
    if (*(s16 *)(a + 0x2e) == 0) gMotionAccum = 0;
    {
        char *b = gCamera;
        if (*(f32 *)(b + 0x10) <= *(f32 *)0x218540) {
            if (*(s16 *)(a + 0x2e) >= 7)
                start_motion(gCamera,gCameraMotion,0x12,0xA,0x28,2);
        }
    }
    if (gMotionAccum >= 0x19)
        start_motion(gCamera,gCameraMotion,0x12,0xA,0x4B,2);
    c = gContacts;
    if (*(s32 *)(c+0x420) != 0 && *(s16 *)(c+0x436) != 0) {
        char *b = gCamera;
        if (*(f32 *)(b+0x10) > 0.0f) *(f32 *)(b+0x10)=0.0f;
        start_motion(gCamera,gCameraMotion,0x12,0xA,0x4B,2);
    }
    if (gInputHeld & 0x80) {
        if (gFrameTicks >= 3)
            D_80030E48 = D_800458A8 * *(f32 *)0x218544;
        else
            D_80030E48 = D_800458A8;
    }
    update_camera_axis_speeds_from_input();
}
