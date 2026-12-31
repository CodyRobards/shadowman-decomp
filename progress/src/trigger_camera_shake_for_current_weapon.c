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

s32 apply_weapon_camera_shake(f32);
extern u8 gWeaponInfo[];
extern u8 *gActor;

/**
 * Fire the current weapon's camera shake: passes the f32 at +0x10 of
 * the current weapon's entry in gWeaponInfo (entry selected by the
 * byte at gActor+0x40, stride 0x6C) to apply_weapon_camera_shake,
 * which applies the shake strength from the same entry. This copy
 * has no direct callers and is reached through a pointer/table;
 * shake_camera_for_current_weapon is an identical copy elsewhere.
 */
void trigger_camera_shake_for_current_weapon(void) {
    u8 *weaponInfoBase;
    weaponInfoBase = gWeaponInfo;
    apply_weapon_camera_shake(*(f32 *)((gActor[0x40] * 0x6C) + weaponInfoBase + 0x10));
}
