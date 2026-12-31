/* adapted from similar verified C in play_weapon_camera_shake_sound in Shadowman (matched), with its names changed by decompdecomp */
extern char gWeaponInfo[];
extern s32 gBody;
extern void *gActor;
s32 apply_weapon_camera_shake(f32);
void play_sound();

/**
 * Weapon-action callback (called through a table): passes the current weapon's shake parameter
 * (gWeaponInfo field at +0x10, weapon index from gActor+0x40, stride 0x6C) to
 * apply_weapon_camera_shake; if the shake applies (returns 1), plays sound 67 at the body position
 * (gBody+0x24).
 */
void weapon_shake_sound_67(void) {
    u8 *weaponInfo;
    weaponInfo = gWeaponInfo;
    if ((apply_weapon_camera_shake(*(f32 *)((((u8 *)gActor)[0x40] * 0x6C) + weaponInfo + 0x10)) & 0xFF) == 1) {
        play_sound(67, gBody + 0x24, 0);
    }
}
