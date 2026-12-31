extern char gWeaponInfo[];
extern s32 gBody;
extern void *gActor;
s32 apply_weapon_camera_shake(f32);
void play_sound();

/**
 * Tries to apply the current weapon's camera shake (passing the float at weapon-info +0x10 for the
 * weapon selected by gActor's weapon index, stride 0x6C); if a shake was applied, plays positional
 * sound 0x4E at the body position (gBody+0x24).
 */
void play_weapon_camera_shake_sound(void) {
    u8 *weaponInfo;
    weaponInfo = gWeaponInfo;
    if ((apply_weapon_camera_shake(*(f32 *)((((u8 *)gActor)[0x40] * 0x6C) + weaponInfo + 0x10)) & 0xFF) == 1) {
        play_sound(0x4E, gBody + 0x24, 0);
    }
}
