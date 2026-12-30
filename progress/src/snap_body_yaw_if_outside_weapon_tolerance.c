f32 absolute_yaw_difference(f32, f32);
f32 get_actor_yaw_difference(s32 *, void *);
s32 commit_actor_attack(u8);

/* One 0x6C-byte weapon entry in gWeaponInfo; only the yaw tolerance used here. */
typedef struct {
    u8 pad00[0x0D];
    s8 yawTolerance;
    u8 pad0E[0x6C - 0x0E];
} SnapWeaponInfo;

extern SnapWeaponInfo gWeaponInfo[];
extern ShadowmanActorBody *gBody;
extern ShadowmanActorNode *gActor;

/**
 * Begin the current actor's attack, then snap the body yaw to the actor's
 * desired yaw if the yaw error is outside the current weapon's tolerance.
 * Commits the attack using the actor's attack type, reads the weapon's
 * yawTolerance (gWeaponInfo entry selected by the actor's weapon index),
 * and compares it against the absolute difference between the body's
 * current yaw error and the desired yaw (the u16 at actor+0x2C). When the
 * tolerance is the smaller value, the body yaw (gBody rotation[1]) is set
 * to that desired yaw. The two arguments passed to
 * get_actor_yaw_difference are ignored by that function; they are kept
 * because the original call sets them up.
 */
void snap_body_yaw_if_outside_weapon_tolerance(void) {
    SnapWeaponInfo *weaponInfo;
    f32 desiredYaw;
    f32 weaponTolerance;

    commit_actor_attack(gActor->attackType);
    weaponInfo = gWeaponInfo;
    desiredYaw = (f32)gActor->savedYaw;
    weaponTolerance = (f32)weaponInfo[gActor->weaponIndex].yawTolerance;
    if (weaponTolerance < absolute_yaw_difference(get_actor_yaw_difference((s32 *)weaponInfo, gActor), desiredYaw)) {
        gBody->rotation[1] = (f32)gActor->savedYaw;
    }
}
