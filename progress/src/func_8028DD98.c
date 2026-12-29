typedef struct { f32 x; f32 y; f32 z; } Vec;
typedef struct { u8 pad0[0x40]; u8 unk40; u8 pad41[3]; s32 unk44; u8 pad48[0x24]; f32 unk6C; } Actor;
typedef struct { u8 pad0[0x24]; Vec pos; } Camera;
typedef struct { u8 pad0[0x30]; f32 unk30; u8 pad34[0x38]; } Weapon;
extern void func_8026FCC4(Vec, Vec, f32);
extern Weapon gWeaponInfo[];
extern Camera *D_8006A4FC;
extern Vec gCamera[];
extern Actor *D_8007AFF8;

s32 func_8028DD98(s32 arg0, f32 arg1) {
    Vec b;
    Vec a;

    if (arg1 == 0.0f) {
        return 1;
    }
    if (D_8007AFF8->unk6C != *(f32 *)0x2154E4) {
        D_8007AFF8->unk6C = *(f32 *)0x2154E4;
        D_8007AFF8->unk44 &= ~0x400;
    }
    a.x = gCamera[3].x;
    a.y = gCamera[3].y + *(f32 *)0x2154E8;
    a.z = gCamera[3].z;
    b.x = D_8006A4FC->pos.x;
    b.y = D_8006A4FC->pos.y + gWeaponInfo[D_8007AFF8->unk40].unk30 + *(f32 *)0x2154EC;
    b.z = D_8006A4FC->pos.z;
    func_8026FCC4(a, b, *(f32 *)0x2154F0);
    return 0;
}
