typedef struct { u8 pad0[0x4C]; s32 file; s16 anim; s16 model; u8 pad54[0x10]; s16 unk64; s16 unk66; u8 pad68[4]; } Weapon;
typedef struct { u8 pad0[0x64]; void *unk64; u8 pad68[0x18]; s32 unk80; } Obj;
typedef struct { u8 pad0[0x48]; s32 unk48; } Sub;
typedef struct { u8 pad0[0x10C]; Sub *unk10C; } Actor;
extern void *load_shape(s32, s32);
extern s32 lookup_texture_entry(s32, s16);
extern s32 lookup_remap_index_source(s32, s32);
extern void remap_shape_indices(s32, void *);
extern const Weapon gWeaponInfo[];
extern Obj *gBody;
extern Actor *gActor;
void apply_weapon_model(u8 arg0) {
    s32 v;
    gBody->unk64 = load_shape(gWeaponInfo[arg0].file, gWeaponInfo[arg0].anim);
    gBody->unk80 = lookup_texture_entry(gWeaponInfo[arg0].file, gWeaponInfo[arg0].model);
    { Sub *s = gActor->unk10C; s->unk48 = lookup_remap_index_source(gWeaponInfo[arg0].file, gWeaponInfo[arg0].unk64); remap_shape_indices(s->unk48, gBody->unk64); }
}
