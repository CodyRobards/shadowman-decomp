typedef struct { f32 x; f32 y; f32 z; } Vec;
typedef struct { u8 pad0[0x40]; u8 unk40; u8 pad41[3]; s32 unk44; u8 pad48[0x24]; f32 unk6C; Vec unk70; } Actor;
typedef struct { u8 pad0[0x24]; Vec pos; } Camera;
typedef struct { u8 pad0[0x30]; f32 unk30; u8 pad34[0x38]; } Weapon;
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

s32 aim_or_commit_actor_attack(s32 arg0) {
    s32 r;
    if (get_actor_weapon_stat_tenths() == 0) {
        return 0;
    }
    gSavedActorTimer = gActor->unk6C;
    if (gActor->unk6C != *(f32 *)0x213F0C) {
        gActor->unk6C = *(f32 *)0x213F0C;
        gActor->unk44 &= ~0x400;
    }
    if (gSavedActorTimer != 0.0f) {
        gAttackAimTarget.x = gCamera[3].x;
        gAttackAimTarget.y = gCamera[3].y + *(f32 *)0x213F10;
        gAttackAimTarget.z = gCamera[3].z;
        gAimOrigin.x = gBody->pos.x;
        gAimOrigin.y = gBody->pos.y + gWeaponInfo[gActor->unk40].unk30 + *(f32 *)0x213F14;
        gAimOrigin.z = gBody->pos.z;
        record_actor_aim_points(gAimOrigin, gAttackAimTarget, *(f32 *)0x213F18);
        r = 0;
    } else {
        gActor->unk70.x = gCamera[3].x;
        gActor->unk70.y = gCamera[3].y;
        gActor->unk70.z = gCamera[3].z;
        commit_actor_attack(arg0 & 0xFF);
        r = 1;
    }
    return r;
}

