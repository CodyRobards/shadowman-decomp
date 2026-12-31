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

/* One weapon-info record (0x6C bytes) in gWeaponInfo. Only the shake
 * float at +0x10, forwarded to apply_weapon_camera_shake, is read here. */
typedef struct {
    u8 pad00[0x10];
    f32 shakeAmount;
    u8 pad14[0x6C - 0x14];
} WeaponShakeInfo;

/* Current actor: the weapon index byte at +0x40 selects the record. */
typedef struct {
    u8 pad00[0x40];
    u8 weaponIndex;
} ActorWeaponIndex;

s32 apply_weapon_camera_shake(f32);
extern WeaponShakeInfo gWeaponInfo[];
extern ActorWeaponIndex *gActor;

/**
 * Shake the camera for the current actor's weapon attack: passes the
 * shakeAmount (+0x10) of the weapon-info record selected by the current
 * actor's weapon index (gActor+0x40) to apply_weapon_camera_shake.
 * Identical stub copied into several actor units (see
 * shake_camera_for_current_weapon); this copy sits in the
 * weapon-attack unit after start_actor_weapon_attack.
 */
void shake_camera_for_actor_weapon_attack(void) {
    apply_weapon_camera_shake(gWeaponInfo[gActor->weaponIndex].shakeAmount);
}
