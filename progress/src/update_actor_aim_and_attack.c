typedef struct { f32 x, y, z; } Vec;
typedef struct { u8 pad0[0x40]; u8 weaponIndex; u8 pad41[3]; s32 flags; u8 pad48[7]; s8 attackPhase; u8 pad50[0x1C]; f32 aimTimer; Vec attackTargetPos; } Actor;
typedef struct { u8 pad0[0x24]; Vec bodyPosition; } Camera;
typedef struct { u8 pad0[0x30]; f32 heightOffset; u8 pad34[0x38]; } Weapon;
extern void commit_actor_attack(); extern void reset_actor_attack_state(void); extern void record_actor_aim_points(Vec, Vec, f32);
extern Weapon gWeaponInfo[]; extern Camera *gBody; extern Vec gCamera[]; extern Vec gAimOrigin, gAttackAimTarget; extern Actor *gActor; extern f32 gSavedActorTimer;
/**
 * Steps the current actor's attack aim for one tick. While the actor's aim timer is non-zero it
 * records the aim line from the raised body position to the offset camera position and returns 0; when
 * the timer reaches zero it stores the camera position as the attack target, commits the attack with
 * attackState, resets the attack state, and returns 1. Actors already in attack phase 2 or higher are
 * left alone.
 */
s32 update_actor_aim_and_attack(s32 attackState) {
    if (gActor->attackPhase >= 2) return 0;
    if (gActor->attackPhase < 2) {
        gSavedActorTimer = gActor->aimTimer;
        if (gActor->aimTimer != *(f32 *)0x213F1C) { gActor->aimTimer = *(f32 *)0x213F1C; gActor->flags &= ~0x400; }
        if (gSavedActorTimer != 0.0f) {
            gAttackAimTarget.x = gCamera[3].x; gAttackAimTarget.y = gCamera[3].y + *(f32 *)0x213F20; gAttackAimTarget.z = gCamera[3].z;
            gAimOrigin.x = gBody->bodyPosition.x; gAimOrigin.y = gBody->bodyPosition.y + gWeaponInfo[gActor->weaponIndex].heightOffset + *(f32 *)0x213F24; gAimOrigin.z = gBody->bodyPosition.z;
            record_actor_aim_points(gAimOrigin, gAttackAimTarget, *(f32 *)0x213F28); return 0;
        }
        gActor->attackPhase = 0; gActor->attackTargetPos.x = gCamera[3].x; gActor->attackTargetPos.y = gCamera[3].y; gActor->attackTargetPos.z = gCamera[3].z;
        commit_actor_attack(attackState & 0xFF); reset_actor_attack_state(); return 1;
    }
    return 0;
}
