extern s32 gInputHeld;
extern s32 gInputPressed;
extern s32 gActorSlots;
extern f32 D_8003AD88;
extern s32 gCameraMotion;
extern s32 gCamera[];
s32 start_motion(void *a, void *b, s32 c, s32 d, s32 e, s32 f);
void update_underwater_camera_motions(void);
void update_water_impulse(void);
s32 camera_under_water(void);

typedef struct { s32 v; } Field_s32;
void func_802CD43C(void) {
    update_underwater_camera_motions();
    gCamera[6] = 0;
    update_water_impulse();
    if (gInputHeld & 1) {
        start_motion(gCamera, &gCameraMotion, 0x24, 0xA, 0x8C, 2);
        return;
    }
    if (gInputPressed & 0x80) {
        start_motion(gCamera, &gCameraMotion, 0x28, 0xA, 0x1E, 2);
        *(s32 *)((((Field_s32 *) ((char *)&gCameraMotion + 0x44))->v) + 0x14C) = 0;
        *(s32 *)((((Field_s32 *) ((char *)&gCameraMotion + 0x44))->v) + 0x20C) = 0;
    }
    if (camera_under_water() == 0) {
        start_motion(gCamera, &gCameraMotion, 0, 0xA, 0x28, 2);
    }
    if ((gInputHeld & 0x28) != 0x28) {
        if (!(gInputHeld & 0x01000000)) {
            start_motion(gCamera, &gCameraMotion, 0x23, 0xA, 0x8C, 2);
        }
    }
    {
        char *base = (char *)&gActorSlots;
        f32 v;
        if (*(s32 *)(base + 8) != 0) {
            if (*(s32 *)(base + 0x18) != 0) {
                D_8003AD88 = *(f32 *)0x2187E4;
                return;
            }
            v = *(f32 *)0x2187E8;
        } else {
            if (*(s32 *)(base + 0x18) != 0) {
                v = *(f32 *)0x2187E8;
            } else {
                v = *(f32 *)0x2187EC;
            }
        }
        D_8003AD88 = v;
    }
}
