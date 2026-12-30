typedef struct { f32 x; f32 y; f32 z; } Vec;
typedef struct { u8 pad0[0x40]; u8 weaponIndex; u8 pad41[3]; s32 flags; u8 pad48[0x24]; f32 attackTimer; Vec attackAimPoint; } Actor;
typedef struct { u8 pad0[0x24]; Vec pos; } Camera;
typedef struct { u8 pad0[0x30]; f32 aimYOffset; u8 pad34[0x38]; } Weapon;
extern u16 get_actor_weapon_stat_tenths(void);
extern void commit_actor_attack();
extern void record_actor_aim_points(Vec, Vec, f32);
extern Weapon gWeaponInfo[];
extern Camera *gBody;
extern Vec gCamera[];
extern Vec gAimOrigin;
extern Vec gAttackAimTarget;
extern Actor *gActor;
extern f32 gSavedActorTimer;

/**
 * Two-phase actor attack, driven by polling through a table (no direct
 * callers): returns 1 on the frame it commits the attack, 0 otherwise.
 * Does nothing when the actor's weapon stat (in tenths) is zero. First
 * phase: save attackTimer, reset it to the sentinel float at 0x213F0C
 * (clearing flag 0x400, the aim-recorded bit record_actor_aim_points sets),
 * build the aim origin (body position plus the weapon's aim Y offset and
 * the constant at 0x213F14) and aim target (camera slot 3, Y shifted by the
 * constant at 0x213F10), record them, and return 0. Next phase, when the
 * saved timer is zero: copy camera slot 3 into the actor's attack aim
 * point, commit the attack with the low byte of attackState as the new
 * actor state, and return 1. The float at 0x213F18 is passed through to
 * record_actor_aim_points.
 */
s32 aim_or_commit_actor_attack(s32 attackState) {
    s32 committed;
    if (get_actor_weapon_stat_tenths() == 0) {
        return 0;
    }
    gSavedActorTimer = gActor->attackTimer;
    if (gActor->attackTimer != *(f32 *)0x213F0C) {
        gActor->attackTimer = *(f32 *)0x213F0C;
        gActor->flags &= ~0x400;
    }
    if (gSavedActorTimer != 0.0f) {
        gAttackAimTarget.x = gCamera[3].x;
        gAttackAimTarget.y = gCamera[3].y + *(f32 *)0x213F10;
        gAttackAimTarget.z = gCamera[3].z;
        gAimOrigin.x = gBody->pos.x;
        gAimOrigin.y = gBody->pos.y + gWeaponInfo[gActor->weaponIndex].aimYOffset + *(f32 *)0x213F14;
        gAimOrigin.z = gBody->pos.z;
        record_actor_aim_points(gAimOrigin, gAttackAimTarget, *(f32 *)0x213F18);
        committed = 0;
    } else {
        gActor->attackAimPoint.x = gCamera[3].x;
        gActor->attackAimPoint.y = gCamera[3].y;
        gActor->attackAimPoint.z = gCamera[3].z;
        commit_actor_attack(attackState & 0xFF);
        committed = 1;
    }
    return committed;
}
