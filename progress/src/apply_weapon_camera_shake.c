f32 func_80272214(void);
void add_camera_shake(f32, s32, s32, s32);
extern u8 gWeaponInfo[];
extern s32 gBody;
extern u8 *gActor;
extern f32 D_213F00;

s32 apply_weapon_camera_shake(void) {
    s32 ret;
    s32 temp_s0;

    temp_s0 = gWeaponInfo[gActor[0x40] * 0x6C + 0x24] * 0x64;
    if (func_80272214() == *(f32 *)0x213F00) {
        ret = 0;
    } else {
        add_camera_shake((f32) temp_s0, gBody + 0x24, 0, -1);
        ret = 1;
    }
    return ret;
}

