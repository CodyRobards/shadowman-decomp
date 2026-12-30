typedef struct { f32 x; f32 y; f32 z; } Vec;
typedef struct { u8 pad0[0x3C]; u8 unk3C; u8 pad3D[3]; u8 unk40; u8 pad41[3]; s32 unk44; s32 unk48; u8 pad4C[8]; u8 unk54; u8 pad55[0x17]; f32 unk6C; } Actor;
typedef struct { u8 pad0[0x24]; Vec pos; } Camera;
typedef struct { u8 pad0[0x30]; f32 unk30; u8 pad34[0x38]; } Weapon;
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

s32 func_8026F078(s8 arg0) {
    f32 d;

    if (!(gActor->unk48 & 0x1000)) {
        gActor->unk44 |= 0x80000000;
        gSavedActorTimer = gActor->unk6C;
        if (gActor->unk6C == 0.0f) {
            gActor->unk44 &= ~0x400;
            gActor->unk6C = -1.0f;
            return 0;
        }
        d = get_actor_yaw_difference();
        if (gSavedActorTimer > 0.0f || d < gAimYawLimits[1] || gAimYawFarLimit < d) {
            Actor *a;
            Actor *a_b1;
            gActor->unk44 &= 0x7FFFFFFF;
            commit_actor_attack(arg0 & 0xFF);
            a = gActor;
            a->unk3C = 2;
            {
                s32 flags = a->unk44;
                a_b1 = gActor;
                a->unk6C = -1.0f;
                a->unk44 = flags & ~0x400;
            }
            a_b1->unk54 = 0xA;
            return 1;
        }
        gAttackAimTarget.x = gCamera[3].x;
        gAttackAimTarget.y = gCamera[3].y + 55.0f;
        gAttackAimTarget.z = gCamera[3].z;
        gAimOrigin.x = gBody->pos.x;
        gAimOrigin.y = gBody->pos.y + gWeaponInfo[gActor->unk40].unk30 + 200.0f;
        gAimOrigin.z = gBody->pos.z;
        record_actor_aim_points(gAimOrigin, gAttackAimTarget, 1.0f);
    }
    return 0;
}
