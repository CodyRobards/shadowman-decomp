/* draft from the matched look-alike shake_camera_for_current_weapon_8028C448 (100% similar), tried by autopilot */
/* identical to shake_camera_for_current_weapon (matched), with its names changed by decompdecomp */
#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))
#define M2C_ERROR(desc) (0)
#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif
/* machine draft (m2c) for gcc-2.7.2-kmc -G0 -mips3 -mgp32 -mfp32 -O2, tried by autopilot */

s32 apply_weapon_camera_shake(f32);
extern u8 gWeaponInfo[];
extern void *gActor;

/**
 * Shakes the camera for the current weapon: reads the weapon index byte at gActor+0x40, selects that
 * stride-0x6C entry in gWeaponInfo, and passes its float at +0x10 to apply_weapon_camera_shake. One of
 * several byte-identical entries reached through a table rather than a direct call; compare
 * shake_camera_for_current_weapon.
 */
void shake_camera_for_current_weapon_2(void) {
    u8 *weaponInfoBase;
    weaponInfoBase = gWeaponInfo;
    apply_weapon_camera_shake(M2C_FIELD(((M2C_FIELD(gActor, u8 *, 0x40) * 0x6C) + weaponInfoBase), f32 *, 0x10));
}
