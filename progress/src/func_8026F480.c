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
extern Vec D_8007AFD0;
extern Actor *gActor;
extern f32 D_8007B008[];
extern f32 D_8007B010;
extern f32 D_8007B0A4;

s32 func_8026F480(u8 arg0, f32 arg1) {
    f32 d, b;
    if (gActor->unk48 & 0x1000) return 0;
    D_8007B0A4 = gActor->unk6C;
    gActor->unk44 |= 0x80000000;
    if (D_8007B0A4 == 0.0f) {
        gActor->unk44 &= ~0x400;
        gActor->unk6C = *(f32 *)0x213EE8;
        return 0;
    }
    b = gActor->unk80;
    d = get_actor_yaw_difference();
    if (arg1 * arg1 < b) D_8007B0A4 = *(f32 *)0x213EEC;
    if (D_8007B0A4 > 0.0f || d < D_8007B008[1] || D_8007B010 < d) {
        { commit_actor_attack(arg0); }
        gActor->unk6C = *(f32 *)0x213EF0;
        gActor->unk44 &= ~0x400;
        gActor->unk3C = 2;
        gActor->unk44 &= 0x7FFFFFFF;
        gActor->unk54 = 0xA;
        return 1;
    }
    D_8007AFD0.x = gCamera[3].x;
    D_8007AFD0.y = gCamera[3].y + *(f32 *)0x213EF4;
    D_8007AFD0.z = gCamera[3].z;
    gAimOrigin.x = gBody->pos.x;
    gAimOrigin.y = gBody->pos.y + gWeaponInfo[gActor->unk40].unk30 + *(f32 *)0x213EF8;
    gAimOrigin.z = gBody->pos.z;
    record_actor_aim_points(gAimOrigin, D_8007AFD0, *(f32 *)0x213EFC);
    return 0;
}
