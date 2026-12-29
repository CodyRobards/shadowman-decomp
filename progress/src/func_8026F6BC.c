typedef struct { u8 pad0[0x4C]; s32 file; s16 anim; s16 model; u8 pad54[0x10]; s16 unk64; s16 unk66; u8 pad68[4]; } Weapon;
typedef struct { u8 pad0[0x64]; void *unk64; u8 pad68[0x18]; s32 unk80; } Obj;
typedef struct { u8 pad0[0x48]; s32 unk48; } Sub;
typedef struct { u8 pad0[0x10C]; Sub *unk10C; } Actor;
extern void *func_8023A1D0(s32, s32);
extern s32 func_8021DD0C(s32, s16);
extern s32 func_8023CA10(s32, s32);
extern void func_8023CD3C(s32, void *);
extern const Weapon gWeaponInfo[];
extern Obj *D_8006A4FC;
extern Actor *D_8007AFF8;
void func_8026F6BC(u8 arg0) {
    s32 v;
    D_8006A4FC->unk64 = func_8023A1D0(gWeaponInfo[arg0].file, gWeaponInfo[arg0].anim);
    D_8006A4FC->unk80 = func_8021DD0C(gWeaponInfo[arg0].file, gWeaponInfo[arg0].model);
    { Sub *s = D_8007AFF8->unk10C; s->unk48 = func_8023CA10(gWeaponInfo[arg0].file, gWeaponInfo[arg0].unk64); func_8023CD3C(s->unk48, D_8006A4FC->unk64); }
}
