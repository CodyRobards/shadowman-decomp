typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec80274F0C;

typedef struct {
    u8 pad0[0x20];
    s16 moveNode;
    u8 pad22[0x1A];
    u8 currentMode;
    u8 pad3D[3];
    u8 actorType;
    u8 pad41[3];
    s32 flags;
    u8 pad48[7];
    s8 aimCount;
    u8 pad50[0x1C];
    f32 speed;
    Vec80274F0C attackTarget;
} Actor80274F0C;

typedef struct {
    u8 pad0[0x24];
    Vec80274F0C position;
} Camera80274F0C;

typedef struct {
    u8 pad0[0x30];
    f32 aimHeightOffset;
    u8 pad34[0x38];
} Weapon80274F0C;

extern void commit_actor_attack();
extern void reset_actor_attack_state(void);
extern void record_actor_aim_points(Vec80274F0C, Vec80274F0C, f32);
extern Weapon80274F0C gWeaponInfo[];
extern Camera80274F0C *gBody;
extern Vec80274F0C gCamera[];
extern Vec80274F0C gAimOrigin;
extern Vec80274F0C gAttackAimTarget;
extern Actor80274F0C *gActor;
extern f32 gSavedActorTimer;

/**
 * Aims the current actor at camera-table point 3, or commits its attack when the passed speed is zero.
 * It records the aim origin/target for the body and actor type, resets the actor speed from a ROM
 * constant when it changed, and returns 1 only when an attack was committed.
 */
s32 try_record_aim_or_commit_attack(s32 attackState, f32 speed) {
    if (gActor->moveNode == -1 && gActor->aimCount < 2) {
        if (speed == 0.0f) {
            gActor->aimCount = 0;
            gActor->attackTarget.x = gCamera[3].x;
            gActor->attackTarget.y = gCamera[3].y;
            gActor->attackTarget.z = gCamera[3].z;
            gActor->flags |= 0x40;
            gActor->currentMode = 2;
            commit_actor_attack(attackState & 0xFF);
            reset_actor_attack_state();
            return 1;
        }
        gSavedActorTimer = gActor->speed;
        if (gActor->speed != *(f32 *)0x214240) {
            gActor->speed = *(f32 *)0x214240;
            gActor->flags &= ~0x400;
        }
        gAttackAimTarget.x = gCamera[3].x;
        gAttackAimTarget.y = gCamera[3].y + *(f32 *)0x214244;
        gAttackAimTarget.z = gCamera[3].z;
        gAimOrigin.x = gBody->position.x;
        gAimOrigin.y = gBody->position.y + gWeaponInfo[gActor->actorType].aimHeightOffset + *(f32 *)0x214248;
        gAimOrigin.z = gBody->position.z;
        record_actor_aim_points(gAimOrigin, gAttackAimTarget, *(f32 *)0x21424C);
    }
    return 0;
}
