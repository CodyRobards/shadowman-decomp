/* adapted from similar verified C in play_weapon_camera_shake_sound in Shadowman (matched), with its names changed by decompdecomp */
extern char gWeaponInfo[];
extern s32 gBody;
extern void *gActor;
s32 apply_weapon_camera_shake(f32);
void play_sound();

/**
 * Applies the current weapon's camera shake using the shake amount stored for the weapon indexed by
 * gActor+0x40 in gWeaponInfo (stride 0x6C, field +0x10); when the shake is applied
 * (apply_weapon_camera_shake returns 1) it plays sound 67 at the body position gBody+0x24.
 */
void fire_weapon_shake_sound_67(void) {
    u8 *weaponInfo;
    weaponInfo = gWeaponInfo;
    if ((apply_weapon_camera_shake(*(f32 *)((((u8 *)gActor)[0x40] * 0x6C) + weaponInfo + 0x10)) & 0xFF) == 1) {
        play_sound(67, gBody + 0x24, 0);
    }
}
