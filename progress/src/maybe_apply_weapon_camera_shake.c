extern void *gBody;
extern f32 gCameraPosY;
extern void *gActor;
extern u8 gWeaponInfo[];
s32 apply_weapon_camera_shake(f32);

/**
 * Applies the current weapon's camera shake when the actor is at about camera height: if the body
 * position Y (gBody+0x28) differs from gCameraPosY by less than the ROM limit constant, it passes the
 * current weapon's field at +0x10 (weapon index from gActor+0x40, 0x6C-byte stride in gWeaponInfo) to
 * apply_weapon_camera_shake. Otherwise it does nothing.
 */
void maybe_apply_weapon_camera_shake(void) {
    u8 *weaponInfo;
    u8 *weapon;
    f64 heightDifference;
    heightDifference = (f64)(*(f32 *)((u8 *)gBody + 0x28) - gCameraPosY);
    if (fabs(heightDifference) < *(f64 *)0x00214EB8) {
        weaponInfo = gWeaponInfo;
        weapon = weaponInfo + *(u8 *)((u8 *)gActor + 0x40) * 0x6C;
        apply_weapon_camera_shake(*(f32 *)(weapon + 0x10));
    }
}

