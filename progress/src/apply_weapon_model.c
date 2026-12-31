typedef struct { u8 pad0[0x4C]; s32 file; s16 anim; s16 model; u8 pad54[0x10]; s16 remapIndex; s16 pad66; u8 pad68[4]; } Weapon;
typedef struct { u8 pad0[0x64]; void *shape; u8 pad68[0x18]; s32 textureEntry; } Body;
typedef struct { u8 pad0[0x48]; s32 indexSource; } ActorMotion;
typedef struct { u8 pad0[0x10C]; ActorMotion *motionData; } Actor;
extern void *load_shape(s32, s32);
extern s32 lookup_texture_entry(s32, s16);
extern s32 lookup_remap_index_source(s32, s32);
extern void remap_shape_indices(s32, void *);
extern const Weapon gWeaponInfo[];
extern Body *gBody;
extern Actor *gActor;

/**
 * Applies the weapon-model entry weaponIndex from gWeaponInfo to the
 * current actor: loads its shape (file/anim) into the body (+0x64),
 * looks up its texture entry (file/model) into the body (+0x80), then
 * looks up the remap index source for (file, remapIndex), stores it in
 * the actor's motion data (+0x48), and remaps the body shape's indices
 * against it. The unused local `v` is kept: it pads the stack frame
 * and is required for the match.
 */
void apply_weapon_model(u8 weaponIndex) {
    s32 unused;
    gBody->shape = load_shape(gWeaponInfo[weaponIndex].file, gWeaponInfo[weaponIndex].anim);
    gBody->textureEntry = lookup_texture_entry(gWeaponInfo[weaponIndex].file, gWeaponInfo[weaponIndex].model);
    { ActorMotion *motionData = gActor->motionData; motionData->indexSource = lookup_remap_index_source(gWeaponInfo[weaponIndex].file, gWeaponInfo[weaponIndex].remapIndex); remap_shape_indices(motionData->indexSource, gBody->shape); }
}
