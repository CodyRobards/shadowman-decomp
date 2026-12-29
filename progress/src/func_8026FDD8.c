typedef struct { f32 x; f32 y; f32 z; } Vec;
typedef struct { u8 pad0[0xC]; s32 unkC; u8 pad10[0x30]; u8 unk40; u8 pad41[3]; s32 unk44; u8 pad48[0xC]; s8 unk54; u8 pad55[0x17]; f32 unk6C; Vec unk70; u8 pad7C[4]; f32 unk80; } Actor;
typedef struct { u8 pad0[0x24]; Vec pos; } Camera;
typedef struct { u8 pad0[0x30]; f32 unk30; u8 pad34[0x38]; } Weapon;
extern f32 func_80272260(Actor *);
extern void set_actor_state(s32);
extern void func_802776D8();
extern void func_8026FCC4(Vec, Vec, f32);
extern Weapon gWeaponInfo[];
extern Camera *gBody;
extern Vec gCamera[];
extern Vec D_8007AFC0;
extern Vec D_8007AFD0;
extern Actor *gActor;
extern f32 D_8007B008[];
extern f32 D_8007B010;
extern f32 D_8007B0A4;

s32 func_8026FDD8(f32 arg0, s32 arg1) {
    f32 d;
    f32 k;
    if (!(gActor->unk44 & 0x10000000)) {
        if (gActor->unkC != 0) {
            set_actor_state(4);
            return 1;
        }
        d = func_80272260(gActor);
        D_8007B0A4 = gActor->unk6C;
        k = *(f32 *)0x213F30;
        if (gActor->unk6C != k) {
            gActor->unk6C = k;
            gActor->unk44 &= ~0x400;
        }
        if (gActor->unk54 == 0) {
            if (arg0 * arg0 < gActor->unk80) {
                if (d < D_8007B008[1] || D_8007B010 < d) {
                    return 0;
                }
            }
            D_8007AFD0.x = gCamera[3].x;
            D_8007AFD0.y = gCamera[3].y + *(f32 *)0x213F34;
            D_8007AFD0.z = gCamera[3].z;
            D_8007AFC0.x = gBody->pos.x;
            D_8007AFC0.y = gBody->pos.y + gWeaponInfo[gActor->unk40].unk30 + *(f32 *)0x213F38;
            D_8007AFC0.z = gBody->pos.z;
            func_8026FCC4(D_8007AFC0, D_8007AFD0, *(f32 *)0x213F3C);
            if (D_8007B0A4 == 0.0f) {
                gActor->unk54 = 1;
            }
        } else {
            if ((gActor->unk54 -= 1) <= 0) {
                gActor->unk70.x = gCamera[3].x;
                gActor->unk70.y = gCamera[3].y;
                gActor->unk70.z = gCamera[3].z;
                func_802776D8(arg1 & 0xFF);
                gActor->unk6C = k;
                gActor->unk44 &= ~0x400;
                return 1;
            }
        }
    }
    return 0;
}
