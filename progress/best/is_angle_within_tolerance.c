f32 shortest_angle_difference(f32, f32);
extern f32 gCameraYaw;

s32 is_angle_within_tolerance(f32 arg0, f32 arg1, f32 arg2) {
    f32 temp_fa0;
    s32 temp_a1;
    s32 temp_fv0f;
    s32 var_v0;
    f32 temp;
    s32 temp2;

    temp = arg0 + *(f32 *)0x101F54 + arg1;
    temp_fa0 = temp;
    temp_fv0f = (s32) temp_fa0;
    temp2 = temp_fv0f / 360;
    do { temp_a1 = temp_fv0f % 360; } while (0);
    var_v0 = (!(shortest_angle_difference((f32) temp_a1, gCameraYaw) <= arg2)) ? 0 : 1;
    return var_v0;
}

