f32 func_80272214(void);
void add_camera_shake(f32, s32, s32, s32);
extern u8 gWeaponInfo[];
extern s32 gBody;
extern u8 *gActor;
extern f32 D_213F00;

/**
 * Applies the current weapon's camera shake: strength is the byte at weapon-info offset 0x24 (weapon
 * index from gActor+0x40, stride 0x6C) times 100. If the helper evaluation func_80272214() equals the
 * pool constant at 0x213F00 nothing happens and 0 is returned; otherwise add_camera_shake is called
 * with that strength at the body position (gBody+0x24) and 1 is returned. Note callers pass a float
 * (weapon-info field at +0x10) in $fa0, which this function forwards untouched to func_80272214.
 */
s32 apply_weapon_camera_shake(void) {
    s32 applied;
    s32 shakeStrength100;

    shakeStrength100 = gWeaponInfo[gActor[0x40] * 0x6C + 0x24] * 0x64;
    if (func_80272214() == *(f32 *)0x213F00) {
        applied = 0;
    } else {
        add_camera_shake((f32) shakeStrength100, gBody + 0x24, 0, -1);
        applied = 1;
    }
    return applied;
}

