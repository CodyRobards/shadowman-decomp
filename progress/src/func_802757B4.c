typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec802757B4;

typedef struct {
    u8 pad0[0x14];
    s8 unk14;
    u8 pad15[0xB];
    s16 unk20;
    u8 pad22[0x1E];
    u8 unk40;
    u8 pad41[3];
    s32 unk44;
    u8 pad48[7];
    s8 unk4F;
    u8 pad50[0x1C];
    f32 unk6C;
    Vec802757B4 unk70;
    u8 pad7C[4];
    f32 unk80;
} Actor802757B4;

typedef struct {
    u8 pad0[0x24];
    Vec802757B4 pos;
} Camera802757B4;

typedef struct {
    u8 pad0[0x14];
    f32 unk14;
    f32 unk18;
    u8 pad1C[0x14];
    f32 unk30;
    u8 pad34[0x38];
} Weapon802757B4;

extern void commit_actor_attack();
extern void func_802753F0(void);
extern void record_actor_aim_points(Vec802757B4, Vec802757B4, f32);
extern Weapon802757B4 gWeaponInfo[];
extern Camera802757B4 *gBody;
extern Vec802757B4 gCamera[];
extern Vec802757B4 gAimOrigin;
extern Vec802757B4 gAttackAimTarget;
extern Actor802757B4 *gActor;
extern f32 gSavedActorTimer;

s32 func_802757B4(s32 arg0, f32 arg1) {
    if (gActor->unk20 == -1 && gActor->unk14 <= 0 && gActor->unk4F < 2) {
        if (gWeaponInfo[gActor->unk40].unk14 * gWeaponInfo[gActor->unk40].unk14 < gActor->unk80
            && gActor->unk80 < gWeaponInfo[gActor->unk40].unk18 * gWeaponInfo[gActor->unk40].unk18) {
            if (arg1 == 0.0f) {
                gActor->unk4F = 0;
                gActor->unk70.x = gCamera[3].x;
                gActor->unk70.y = gCamera[3].y;
                gActor->unk70.z = gCamera[3].z;
                gActor->unk44 |= 0x40;
                commit_actor_attack(arg0 & 0xFF);
                func_802753F0();
                return 1;
            }
            gSavedActorTimer = gActor->unk6C;
            if (gActor->unk6C != *(f32 *)0x214278) {
                gActor->unk6C = *(f32 *)0x214278;
                gActor->unk44 &= ~0x400;
            }
            gAttackAimTarget.x = gCamera[3].x;
            gAttackAimTarget.y = gCamera[3].y + *(f32 *)0x21427C;
            gAttackAimTarget.z = gCamera[3].z;
            gAimOrigin.x = gBody->pos.x;
            gAimOrigin.y = gBody->pos.y + gWeaponInfo[gActor->unk40].unk30 + *(f32 *)0x214280;
            gAimOrigin.z = gBody->pos.z;
            record_actor_aim_points(gAimOrigin, gAttackAimTarget, *(f32 *)0x214284);
        }
    }
    return 0;
}
