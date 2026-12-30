typedef struct { f32 x; f32 y; f32 z; } Vec;
typedef struct { u8 pad0[0x20]; s16 currentAnim; u8 pad22[0x1A]; u8 unk3C; u8 pad3D[3]; u8 weaponIndex; u8 pad41[3]; s32 flags; u8 pad48[7]; s8 attackPhase; u8 pad50[0x1C]; f32 attackTimer; Vec attackTargetPos; } Actor;
typedef struct { u8 pad0[0x24]; Vec pos; } Camera;
typedef struct { u8 pad0[0x30]; f32 aimHeightOffset; u8 pad34[0x38]; } Weapon;
extern void commit_actor_attack();
extern void reset_actor_attack_state(void);
extern void record_actor_aim_points(Vec, Vec, f32);
extern Weapon gWeaponInfo[];
extern Camera *gBody;
extern Vec gCamera[];
extern Vec gAimOrigin;
extern Vec gAttackAimTarget;
extern Actor *gActor;
extern f32 gSavedActorTimer;

/**
 * Actor attack charging, called from the actor state machine with the
 * attack state to enter and the remaining charge timer. While the actor
 * is idle (currentAnim == -1) and in an early attack phase (< 2): a timer
 * of exactly zero commits the attack now -- the camera's third position
 * becomes the attack target, flag bit 0x40 is set, the attack is committed
 * with the given state, and the attack state is reset (returns 1).
 * Otherwise the current attack timer is saved, reset to the default
 * constant (clearing flag bit 0x400) if it changed, and the aim origin
 * (body position raised by the weapon's aim height) and aim target
 * (camera position with a Y offset) are recorded for the charging attack.
 * Returns 0 when the attack was not committed.
 */
s32 charge_or_commit_actor_attack(s32 attackState, f32 chargeTimer) {
    if (gActor->currentAnim == -1 && gActor->attackPhase < 2) {
        if (chargeTimer == 0.0f) {
            gActor->attackPhase = 0;
            gActor->attackTargetPos.x = gCamera[3].x;
            gActor->attackTargetPos.y = gCamera[3].y;
            gActor->attackTargetPos.z = gCamera[3].z;
            gActor->flags |= 0x40;
            commit_actor_attack(attackState & 0xFF);
            reset_actor_attack_state();
            return 1;
        }
        gSavedActorTimer = gActor->attackTimer;
        if (gActor->attackTimer != *(f32 *)0x214230) {
            gActor->attackTimer = *(f32 *)0x214230;
            gActor->flags &= ~0x400;
        }
        gAttackAimTarget.x = gCamera[3].x;
        gAttackAimTarget.y = gCamera[3].y + *(f32 *)0x214234;
        gAttackAimTarget.z = gCamera[3].z;
        gAimOrigin.x = gBody->pos.x;
        gAimOrigin.y = gBody->pos.y + gWeaponInfo[gActor->weaponIndex].aimHeightOffset + *(f32 *)0x214238;
        gAimOrigin.z = gBody->pos.z;
        record_actor_aim_points(gAimOrigin, gAttackAimTarget, *(f32 *)0x21423C);
    }
    return 0;
}
