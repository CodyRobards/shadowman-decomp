typedef struct { f32 x; f32 y; f32 z; } Vec;
typedef struct { u8 pad0[0x20]; s16 unk20; u8 pad22[0x1A]; u8 unk3C; u8 pad3D[3]; u8 unk40; u8 pad41[3]; s32 unk44; u8 pad48[7]; s8 unk4F; u8 pad50[0x1C]; f32 unk6C; Vec unk70; } Actor;
typedef struct { u8 pad0[0x24]; Vec pos; } Camera;
typedef struct { u8 pad0[0x30]; f32 unk30; u8 pad34[0x38]; } Weapon;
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

s32 func_80274D6C(s32 arg0, f32 arg1) {
    if (gActor->unk20 == -1 && gActor->unk4F < 2) {
        if (arg1 == 0.0f) {
            gActor->unk4F = 0;
            gActor->unk70.x = gCamera[3].x;
            gActor->unk70.y = gCamera[3].y;
            gActor->unk70.z = gCamera[3].z;
            gActor->unk44 |= 0x40;
            commit_actor_attack(arg0 & 0xFF);
            reset_actor_attack_state();
            return 1;
        }
        gSavedActorTimer = gActor->unk6C;
        if (gActor->unk6C != *(f32 *)0x214230) {
            gActor->unk6C = *(f32 *)0x214230;
            gActor->unk44 &= ~0x400;
        }
        gAttackAimTarget.x = gCamera[3].x;
        gAttackAimTarget.y = gCamera[3].y + *(f32 *)0x214234;
        gAttackAimTarget.z = gCamera[3].z;
        gAimOrigin.x = gBody->pos.x;
        gAimOrigin.y = gBody->pos.y + gWeaponInfo[gActor->unk40].unk30 + *(f32 *)0x214238;
        gAimOrigin.z = gBody->pos.z;
        record_actor_aim_points(gAimOrigin, gAttackAimTarget, *(f32 *)0x21423C);
    }
    return 0;
}
