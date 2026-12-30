typedef struct { f32 x; f32 y; f32 z; } Vec;
typedef struct { u8 pad0[0x3C]; s8 unk3C; u8 pad3D[3]; u8 unk40; u8 pad41[3]; s32 unk44; s32 unk48; u8 pad4C[8]; s8 unk54; u8 pad55[0x17]; f32 unk6C; Vec unk70; u8 pad7C[4]; f32 unk80; } Actor;
typedef struct { u8 pad0[0x24]; Vec pos; } Camera;
typedef struct { u8 pad0[0x14]; f32 unk14; f32 unk18; u8 pad1C[0x14]; f32 unk30; u8 pad34[0x38]; } Weapon;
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

s32 try_actor_attack(u8 arg0, f32 arg1) {
    f32 d, b;
    if (gActor->unk48 & 0x1000) return 0;
    gSavedActorTimer = gActor->unk6C;
    gActor->unk44 |= 0x80000000;
    if (gSavedActorTimer == 0.0f) {
        gActor->unk44 &= ~0x400;
        gActor->unk6C = *(f32 *)0x213EE8;
        return 0;
    }
    b = gActor->unk80;
    d = get_actor_yaw_difference();
    if (arg1 * arg1 < b) gSavedActorTimer = *(f32 *)0x213EEC;
    if (gSavedActorTimer > 0.0f || d < gAimYawLimits[1] || gAimYawFarLimit < d) {
        { commit_actor_attack(arg0); }
        gActor->unk6C = *(f32 *)0x213EF0;
        gActor->unk44 &= ~0x400;
        gActor->unk3C = 2;
        gActor->unk44 &= 0x7FFFFFFF;
        gActor->unk54 = 0xA;
        return 1;
    }
    gAttackAimTarget.x = gCamera[3].x;
    gAttackAimTarget.y = gCamera[3].y + *(f32 *)0x213EF4;
    gAttackAimTarget.z = gCamera[3].z;
    gAimOrigin.x = gBody->pos.x;
    gAimOrigin.y = gBody->pos.y + gWeaponInfo[gActor->unk40].unk30 + *(f32 *)0x213EF8;
    gAimOrigin.z = gBody->pos.z;
    record_actor_aim_points(gAimOrigin, gAttackAimTarget, *(f32 *)0x213EFC);
    return 0;
}
