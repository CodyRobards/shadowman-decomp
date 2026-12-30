typedef struct { f32 x; f32 y; f32 z; } Vec;
typedef struct {
  u8 pad0[0x3C];
  u8 subState;
  u8 pad3D[3];
  u8 weaponIndex;
  u8 pad41[3];
  s32 flags;
  s32 aimFlags;
  u8 pad4C[8];
  u8 attackDelay;
  u8 pad55[0x17];
  f32 attackTimer;
} Actor;
typedef struct { u8 pad0[0x24]; Vec pos; } Camera;
typedef struct { u8 pad0[0x30]; f32 aimHeightOffset; u8 pad34[0x38]; } Weapon;
extern f32 get_actor_yaw_difference(void);
extern void commit_actor_attack(s32);
extern void record_actor_aim_points(Vec, Vec, f32);
extern Weapon gWeaponInfo[];
extern Camera *gBody;
extern Vec gCamera[];
extern Vec gAimOrigin;
extern Vec gAttackAimTarget;
extern Actor *gActor;
extern f32 gAimYawLimits[];
extern f32 gAimYawFarLimit;
extern f32 gSavedActorTimer;

/**
 * Decides once per tick whether the actor fires at its target.
 * Does nothing while aimFlags bit 0x1000 is set. Otherwise it marks the
 * attack pending (flags bit 0x80000000), saves the attack timer, and:
 *  - if there is no attack in progress (timer == 0), clears the aiming
 *    flag, resets the timer to -1 and returns 0;
 *  - if the timer is running, or the yaw to the target is outside the aim
 *    limits, commits the attack with the given attack state and returns 1;
 *  - otherwise records aim points (the camera position raised by 55, and
 *    the body position raised by the weapon's aim-height offset + 200) and
 *    returns 0, still aiming.
 * Callers use the return value to enter the attack animation/state.
 */
s32 attempt_actor_attack(s8 attackState) {
    f32 yawDiff;

    if (!(gActor->aimFlags & 0x1000)) {
        gActor->flags |= 0x80000000;
        gSavedActorTimer = gActor->attackTimer;
        if (gActor->attackTimer == 0.0f) {
            gActor->flags &= ~0x400;
            gActor->attackTimer = -1.0f;
            return 0;
        }
        yawDiff = get_actor_yaw_difference();
        if (gSavedActorTimer > 0.0f || yawDiff < gAimYawLimits[1] || gAimYawFarLimit < yawDiff) {
            Actor *actor;
            Actor *currentActor;
            gActor->flags &= 0x7FFFFFFF;
            commit_actor_attack(attackState & 0xFF);
            actor = gActor;
            actor->subState = 2;
            {
                s32 flags = actor->flags;
                currentActor = gActor;
                actor->attackTimer = -1.0f;
                actor->flags = flags & ~0x400;
            }
            currentActor->attackDelay = 0xA;
            return 1;
        }
        /* Still aiming: target 55 units above the camera position. */
        gAttackAimTarget.x = gCamera[3].x;
        gAttackAimTarget.y = gCamera[3].y + 55.0f;
        gAttackAimTarget.z = gCamera[3].z;
        gAimOrigin.x = gBody->pos.x;
        gAimOrigin.y = gBody->pos.y + gWeaponInfo[gActor->weaponIndex].aimHeightOffset + 200.0f;
        gAimOrigin.z = gBody->pos.z;
        record_actor_aim_points(gAimOrigin, gAttackAimTarget, 1.0f);
    }
    return 0;
}
