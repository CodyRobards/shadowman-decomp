typedef struct { f32 x; f32 y; f32 z; } Vec;
typedef struct { u8 pad0[0xC]; s32 unkC; u8 pad10[0x30]; u8 unk40; u8 pad41[3]; s32 unk44; u8 pad48[0xC]; s8 unk54; u8 pad55[0x17]; f32 unk6C; Vec unk70; u8 pad7C[4]; f32 unk80; } Actor;
typedef struct { u8 pad0[0x24]; Vec pos; } Camera;
typedef struct { u8 pad0[0x30]; f32 unk30; u8 pad34[0x38]; } Weapon;
extern f32 get_actor_yaw_difference(Actor *);
extern void set_actor_state(s32);
extern void commit_actor_attack();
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
 * Two-phase actor attack start. Unless the actor is flagged (0x10000000) or busy, it checks the yaw
 * difference to the target and that attackRange is within the actor's range field; then it stores the
 * camera/body aim points (record_actor_aim_points) and, if the saved timer copy is zero, arms the
 * one-step countdown at +0x54. On later frames that countdown expires, the target point is copied to
 * +0x70 and commit_actor_attack(attackState) fires, returning 1 when the attack has been started.
 */
s32 try_start_actor_attack(f32 attackRange, s32 attackState) {
    f32 yawDifference;
    f32 resetTimerValue;
    if (!(gActor->unk44 & 0x10000000)) {
        if (gActor->unkC != 0) {
            set_actor_state(4);
            return 1;
        }
        yawDifference = get_actor_yaw_difference(gActor);
        gSavedActorTimer = gActor->unk6C;
        resetTimerValue = *(f32 *)0x213F30;
        if (gActor->unk6C != resetTimerValue) {
            gActor->unk6C = resetTimerValue;
            gActor->unk44 &= ~0x400;
        }
        if (gActor->unk54 == 0) {
            if (attackRange * attackRange < gActor->unk80) {
                if (yawDifference < gAimYawLimits[1] || gAimYawFarLimit < yawDifference) {
                    return 0;
                }
            }
            gAttackAimTarget.x = gCamera[3].x;
            gAttackAimTarget.y = gCamera[3].y + *(f32 *)0x213F34;
            gAttackAimTarget.z = gCamera[3].z;
            gAimOrigin.x = gBody->pos.x;
            gAimOrigin.y = gBody->pos.y + gWeaponInfo[gActor->unk40].unk30 + *(f32 *)0x213F38;
            gAimOrigin.z = gBody->pos.z;
            record_actor_aim_points(gAimOrigin, gAttackAimTarget, *(f32 *)0x213F3C);
            if (gSavedActorTimer == 0.0f) {
                gActor->unk54 = 1;
            }
        } else {
            if ((gActor->unk54 -= 1) <= 0) {
                gActor->unk70.x = gCamera[3].x;
                gActor->unk70.y = gCamera[3].y;
                gActor->unk70.z = gCamera[3].z;
                commit_actor_attack(attackState & 0xFF);
                gActor->unk6C = resetTimerValue;
                gActor->unk44 &= ~0x400;
                return 1;
            }
        }
    }
    return 0;
}
