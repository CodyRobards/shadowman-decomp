/**
 * try_actor_attack - decide whether an actor attacks this tick or keeps aiming.
 *
 * Saves the actor's attack timer (+0x6C) into gSavedActorTimer and sets the
 * aiming flag (flags bit 0x80000000). If the saved timer is zero there is
 * nothing to decide yet: clear the aim-points-recorded flag (0x400), reset
 * the timer from the ROM constant at 0x213EE8 and return 0. Otherwise, when
 * the squared distance argument is inside the actor's range threshold the
 * saved timer is replaced by the constant at 0x213EEC. The attack is
 * committed (return 1) when the saved timer is positive or the yaw
 * difference to the body is outside the aim window
 * [gAimYawLimits[1], gAimYawFarLimit]; committing resets the timer, clears
 * both flags, sets attack phase 2 and aim mode 0xA. If the yaw is still
 * inside the window, aim points are recorded instead (target = camera
 * slot 3 raised by a constant, origin = body position raised by the
 * weapon's aim height plus a constant) and 0 is returned. An actor whose
 * status flags (+0x48) have bit 0x1000 set (attack already in progress)
 * returns 0 immediately.
 */
typedef struct { f32 x; f32 y; f32 z; } Vec;
typedef struct { u8 pad0[0x3C]; s8 attackPhase; u8 pad3D[3]; u8 weaponIndex; u8 pad41[3]; s32 flags; s32 statusFlags; u8 pad4C[8]; s8 aimMode; u8 pad55[0x17]; f32 attackTimer; Vec pos; u8 pad7C[4]; f32 rangeThreshold; } Actor;
typedef struct { u8 pad0[0x24]; Vec pos; } Camera;
typedef struct { u8 pad0[0x14]; f32 unk14; f32 unk18; u8 pad1C[0x14]; f32 aimHeightOffset; u8 pad34[0x38]; } Weapon;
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

#define STATUS_ATTACK_IN_PROGRESS 0x1000
#define FLAG_AIM_POINTS_RECORDED  0x400
#define FLAG_AIMING_ACTIVE        0x80000000

s32 try_actor_attack(u8 attackType, f32 targetDistance) {
    f32 yawDiff;
    f32 threshold;
    if (gActor->statusFlags & STATUS_ATTACK_IN_PROGRESS) return 0;
    gSavedActorTimer = gActor->attackTimer;
    gActor->flags |= FLAG_AIMING_ACTIVE;
    if (gSavedActorTimer == 0.0f) {
        gActor->flags &= ~FLAG_AIM_POINTS_RECORDED;
        gActor->attackTimer = *(f32 *)0x213EE8;
        return 0;
    }
    threshold = gActor->rangeThreshold;
    yawDiff = get_actor_yaw_difference();
    if (targetDistance * targetDistance < threshold) gSavedActorTimer = *(f32 *)0x213EEC;
    if (gSavedActorTimer > 0.0f || yawDiff < gAimYawLimits[1] || gAimYawFarLimit < yawDiff) {
        { commit_actor_attack(attackType); }
        gActor->attackTimer = *(f32 *)0x213EF0;
        gActor->flags &= ~FLAG_AIM_POINTS_RECORDED;
        gActor->attackPhase = 2;
        gActor->flags &= 0x7FFFFFFF;
        gActor->aimMode = 0xA;
        return 1;
    }
    gAttackAimTarget.x = gCamera[3].x;
    gAttackAimTarget.y = gCamera[3].y + *(f32 *)0x213EF4;
    gAttackAimTarget.z = gCamera[3].z;
    gAimOrigin.x = gBody->pos.x;
    gAimOrigin.y = gBody->pos.y + gWeaponInfo[gActor->weaponIndex].aimHeightOffset + *(f32 *)0x213EF8;
    gAimOrigin.z = gBody->pos.z;
    record_actor_aim_points(gAimOrigin, gAttackAimTarget, *(f32 *)0x213EFC);
    return 0;
}
