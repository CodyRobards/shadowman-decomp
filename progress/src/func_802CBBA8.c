#define V (*(f32 *)(D_8007BDA8 + 4))
s32 playSound();
s32 start_motion();
s32 apply_camera_impulse();
s32 get_state_value();
extern char gLevels[];
extern s32 gInputHeld;
extern s32 gLevelId;
extern char gCameraMotion[];
extern char gCamera[];
extern char gCameraPos[];
extern char D_8007BDA8[];

void func_802CBBA8(void) {
    char *__base_D_209890;
    s32 var_a0;
    s32 var_a2;
    f32 *var_v0;
    f32 temp_fv0f;

    if (V < *(f32 *)0x2186CC) {
        var_v0 = D_8007BDA8 + 4;
        __base_D_209890 = gLevels;
        if ((*(s16 *)((s8 *)((gLevelId * 0x34) + __base_D_209890) + 8)) == 0) {
            apply_camera_impulse((s32) (fabsf(V + *(f32 *)0x2186D0) * *(f32 *)0x2186D4));
            playSound(0x112, gCameraPos, 0);
            playSound(-1, gCameraPos, 0);
            if (get_state_value(1) <= 0) {
                var_a2 = 0x4E;
                start_motion(gCameraPos - 0x24, gCameraMotion, var_a2, 0xA, 0, 2);
            } else {
                var_a2 = 0x4D;
                start_motion(gCameraPos - 0x24, gCameraMotion, var_a2, 0xA, 0, 2);
            }
            return;
        }
    }
    var_v0 = D_8007BDA8 + 4;
    temp_fv0f = *var_v0;
    var_a0 = -1;
    if ((temp_fv0f < *(f32 *)0x2186D8) || (var_a0 = 0xC5, (temp_fv0f < *(f32 *)0x2186DC))) {
        playSound(var_a0, gCameraPos, 0);
    }
    if (gInputHeld & 1) {
        start_motion(gCamera, gCameraMotion, 0x1E, 0xA, 0, 2);
    } else {
        start_motion(gCamera, gCameraMotion, 0x13, 0xA, 0, 2);
    }
    if (V < *(f32 *)0x2186E0) {
        playSound(0x112, gCameraPos, 0);
    }
}
