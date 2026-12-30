typedef struct { f32 x; f32 y; f32 z; } Vec;
typedef struct { u8 pad0[0x40]; u8 unk40; u8 pad41[3]; s32 unk44; u8 pad48[0x24]; f32 unk6C; Vec unk70; u8 pad7C[4]; f32 unk80; } Actor;
typedef struct { u8 pad0[0x24]; Vec pos; } Camera;
typedef struct { u8 pad0[0x14]; f32 unk14; f32 unk18; u8 pad1C[0x14]; f32 unk30; u8 pad34[0x38]; } Weapon;
extern void set_actor_state();
extern f32 get_actor_yaw_difference(Actor *);
extern void record_actor_aim_points(Vec, Vec, f32);
extern Weapon gWeaponInfo[];
extern Camera *gBody;
extern Vec gCamera[];
extern Vec gAimOrigin;
extern Vec gAttackAimTarget;
extern Actor *gActor;
extern f32 gSavedActorTimer;

/**
 * Tries to aim the current actor at the camera target: if the yaw difference or the actor's aim angle
 * falls outside the current weapon's limits, or forceFallback is positive, it switches the actor to
 * fallbackState and returns 1. Otherwise it saves/restores the actor timer, builds the aim origin
 * (body position raised by the weapon offset) and aim target (camera/copy position), records them via
 * record_actor_aim_points, and returns 0.
 */
s32 try_record_actor_aim(s8 fallbackState, f32 forceFallback) {
    f32 yawDifference;

    gActor->unk44 |= 0x80000000;
    yawDifference = get_actor_yaw_difference(gActor);
    if (yawDifference < *(f32 *)0x213ED0 || *(f32 *)0x213ED4 < yawDifference
        || gActor->unk80 < gWeaponInfo[gActor->unk40].unk14 * gWeaponInfo[gActor->unk40].unk14
        || gWeaponInfo[gActor->unk40].unk18 * gWeaponInfo[gActor->unk40].unk18 < gActor->unk80
        || forceFallback > 0.0f) {
        do { set_actor_state(fallbackState & 0xFF); } while (0);
        return 1;
    }
    gSavedActorTimer = gActor->unk6C;
    if (gActor->unk6C != *(f32 *)0x213ED8) {
        gActor->unk6C = *(f32 *)0x213ED8;
        gActor->unk44 &= ~0x400;
    }
    gAttackAimTarget.x = gCamera[3].x;
    gAttackAimTarget.y = gCamera[3].y + *(f32 *)0x213EDC;
    gAttackAimTarget.z = gCamera[3].z;
    gAimOrigin.x = gBody->pos.x;
    gAimOrigin.y = gBody->pos.y + gWeaponInfo[gActor->unk40].unk30 + *(f32 *)0x213EE0;
    gAimOrigin.z = gBody->pos.z;
    record_actor_aim_points(gAimOrigin, gAttackAimTarget, *(f32 *)0x213EE4);
    return 0;
}

