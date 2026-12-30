typedef struct {
    f32 x;
    f32 y;
    f32 z;
} AttackAimVec3;

typedef struct {
    u8 pad0[0x14];
    s8 unk14;
    u8 pad15[0xB];
    s16 unk20;
    u8 pad22[0x1E];
    u8 weaponIndex;
    u8 pad41[3];
    s32 flags;
    u8 pad48[7];
    s8 attacksFired;
    u8 pad50[0x1C];
    f32 attackTimer;
    AttackAimVec3 savedTargetPos;
    u8 pad7C[4];
    f32 targetDistSq;
} RangeAttackActor;

typedef struct {
    u8 pad0[0x24];
    AttackAimVec3 pos;
} RangeAttackCamera;

typedef struct {
    u8 pad0[0x14];
    f32 minRange;
    f32 maxRange;
    u8 pad1C[0x14];
    f32 aimHeightOffset;
    u8 pad34[0x38];
} RangeAttackWeapon;

extern void commit_actor_attack();
extern void reset_actor_attack_state(void);
extern void record_actor_aim_points(AttackAimVec3, AttackAimVec3, f32);
extern RangeAttackWeapon gWeaponInfo[];
extern RangeAttackCamera *gBody;
extern AttackAimVec3 gCamera[];
extern AttackAimVec3 gAimOrigin;
extern AttackAimVec3 gAttackAimTarget;
extern RangeAttackActor *gActor;
extern f32 gSavedActorTimer;

/**
 * Start the actor's attack if the target is within its weapon's range.
 * When delay is zero the attack is committed immediately (the camera
 * position is saved as the target and 1 is returned); otherwise the aim
 * points are recorded for a deferred attack and 0 is returned. Nothing
 * happens unless the actor is idle and the squared target distance lies
 * between the weapon's squared minimum and maximum range.
 */
s32 begin_attack_if_in_range(s32 attackState, f32 delay) {
    if (gActor->unk20 == -1 && gActor->unk14 <= 0 && gActor->attacksFired < 2) {
        if (gWeaponInfo[gActor->weaponIndex].minRange * gWeaponInfo[gActor->weaponIndex].minRange < gActor->targetDistSq
            && gActor->targetDistSq < gWeaponInfo[gActor->weaponIndex].maxRange * gWeaponInfo[gActor->weaponIndex].maxRange) {
            if (delay == 0.0f) {
                gActor->attacksFired = 0;
                gActor->savedTargetPos.x = gCamera[3].x;
                gActor->savedTargetPos.y = gCamera[3].y;
                gActor->savedTargetPos.z = gCamera[3].z;
                gActor->flags |= 0x40;
                commit_actor_attack(attackState & 0xFF);
                reset_actor_attack_state();
                return 1;
            }
            gSavedActorTimer = gActor->attackTimer;
            if (gActor->attackTimer != *(f32 *)(uintptr_t)0x214278) {
                gActor->attackTimer = *(f32 *)(uintptr_t)0x214278;
                gActor->flags &= ~0x400;
            }
            gAttackAimTarget.x = gCamera[3].x;
            gAttackAimTarget.y = gCamera[3].y + *(f32 *)(uintptr_t)0x21427C;
            gAttackAimTarget.z = gCamera[3].z;
            gAimOrigin.x = gBody->pos.x;
            gAimOrigin.y = gBody->pos.y + gWeaponInfo[gActor->weaponIndex].aimHeightOffset + *(f32 *)(uintptr_t)0x214280;
            gAimOrigin.z = gBody->pos.z;
            record_actor_aim_points(gAimOrigin, gAttackAimTarget, *(f32 *)(uintptr_t)0x214284);
        }
    }
    return 0;
}
