typedef struct { f32 x, y, z; } Vec3;
typedef struct Obj2830 Obj2830;
typedef struct { u16 count; } Skel2830;
typedef struct {
    s16 unk0; s16 unk2; s16 unk4;
    u8 pad6[0x12];
    s16 unk18; s16 unk1A; s16 unk1C;
    s16 unk1E; s16 unk20; s16 unk22;
    u8 pad24[0xC];
    void *unk30;
    void *unk34;
    u8 pad38[6];
    s16 unk3E;
    void *unk40;
    u8 pad44[4];
    Skel2830 *unk48;
    u8 pad4C[4];
} Anim2830;
typedef struct {
    Vec3 pos;
    u16 *unkC;
    u16 *unk10;
    u8 pad14[2];
    s16 unk16; s16 unk18; s16 unk1A;
    u8 pad1C[4];
    s16 unk20; s16 unk22; s16 unk24;
    u8 pad26[0xE];
    s32 unk34;
    u8 unk38;
    u8 pad39[2];
    u8 unk3B; u8 unk3C;
    u8 pad3D[2];
    u8 unk3F; u8 unk40; u8 unk41;
    u8 pad42[2];
    s32 unk44; s32 unk48;
    u8 pad4C[5];
    u8 unk51; u8 pad52; u8 unk53;
    u8 pad54[6];
    s16 unk5A;
    u8 pad5C[0x10];
    f32 unk6C;
    u8 pad70[0x9C];
    Anim2830 *unk10C;
    s32 unk110;
    u8 pad114[4];
} Ai2830;
struct Obj2830 {
    Vec3 unk0;
    Vec3 unkC;
    Vec3 unk18;
    Vec3 unk24;
    f32 unk30;
    u8 pad34[0x30];
    void *unk64;
    void *unk68;
    Ai2830 *unk6C;
    u8 pad70; u8 unk71;
    u16 unk72;
    u8 pad74[4];
    s16 unk78;
    u8 pad7A[4];
    s16 unk7E;
    s32 unk80;
    s32 unk84;
    void *unk88;
};
typedef struct {
    u8 pad0[4];
    u16 unk4;
    u8 pad6[0x42];
    u8 unk48;
    u8 pad49[3];
    s32 unk4C;
    s16 unk50; s16 unk52;
    void *unk54;
    void *unk58;
    void (*unk5C)(Obj2830 *);
    u8 pad60[4];
    s16 unk64; s16 unk66; s16 unk68;
    u8 pad6A[2];
} Type2830;

void *mem_block_alloc_zeroed(s32, s32, s32);
s32 random_next(void);
s32 lookup_texture_entry(s32, s16);
void *create_task(s32, void *, s32, void *, s32);
void *load_shape(s32, s32);
void update_object_rotation_matrix(void *);
void *create_model_instance(void *);
Obj2830 *alloc_object(void);
void *lookup_remap_index_source(s32, s32);
void remap_shape_indices(void *, void *);
void evaluate_animation_set(void *, void *);
void register_object_records_in_texture_table(void *);
void start_motion(void *, void *, s32, s32, s32, s32);
void compute_model_bounding_center(void *, void *);
s32 *get_team_list_heads(void);
u32 get_state_value(s32);
void load_stream_entry_tables(void *, s16, void *, s16, void *);
s32 test_flag(s32);
s32 flag_is_set(s32);
s32 find_level_spawn_arg(Vec3 *);
void *read_streamed_entry_table(void *, s16);
void set_actor_active_flags(Ai2830 *);
void noop_post_spawn_actor_hook(Ai2830 *, Obj2830 *);
void apply_selected_effect_transform(void *);
extern const u8 D_212038[];
extern const Type2830 gWeaponInfo[];
extern u8 D_276424[];
extern s32 gSystemFlags;
extern u16 D_80030C52;
extern u8 gGameArchive[];
extern void *D_8004EC90[];
extern s32 gSoundGroupIndex;
extern u8 gCurrentSoundGroup;
extern s32 gLevelId;
extern Ai2830 *gSavedActor;
extern void *gActorObjectLookupTable[];
extern u8 D_8007B0A8;

/**
 * Spawns an actor of the given type at a position/rotation: rejects spawns blocked by flags or state
 * values, allocates the object and its AI state, loads its shape/model/animation and streamed tables,
 * starts its initial motion, optionally takes a script, creates its task (recording it in a type slot
 * for some types), and links the AI state to the object. Returns the new AI state, or NULL if the
 * spawn is suppressed.
 */
void *spawn_actor(Vec3 *pos, Vec3 *rot, u8 type, u32 flags, u16 *script, u8 arg5)
{
    f32 v[3];
    Obj2830 *obj;
    Ai2830 *ai;
    Anim2830 *anim;
    void *model;
    void *node;
    u32 n;
    s32 slot;
    u32 mask;

    D_8007B0A8 = 0;
    if (type == 8 && gLevelId == 0x12) {
        type = 0x33;
    }
    if (type == 0x24 && (flags & 0xFF) == 0xB && flag_is_set(0x8C) != 0) {
        return NULL;
    }
    switch (type) {
    case 25:
        flags = arg5;
    case 0:
    case 7:
    case 30:
    case 31:
    case 33:
    case 44:
    case 61:
        D_8007B0A8 = arg5;
        if (test_flag(arg5) != 0) {
            return NULL;
        }
        arg5 = 0;
        break;
    }
    do { do {
    mask = (flags | arg5) >> 20;
    mask &= 0x7FF;
    if (mask != 0) {
        n = get_state_value(3) / 100;
        if (!(mask & (1 << (n / 10))) && !(gSystemFlags & 0x1000)) {
            return NULL;
        }
    }
    } while (0); } while (0);
    obj = alloc_object();
    obj->unk84 = 0;
    obj->unk24.x = pos->x;
    obj->unk24.y = pos->y;
    obj->unk24.z = pos->z;
    if (type == 0x1D) {
        apply_selected_effect_transform(obj);
    }
    obj->unk18.x = rot->x;
    obj->unk18.y = rot->y;
    obj->unk18.z = rot->z;
    obj->unk64 = load_shape(gWeaponInfo[type].unk4C, gWeaponInfo[type].unk50);
    obj->unk80 = lookup_texture_entry(gWeaponInfo[type].unk4C, gWeaponInfo[type].unk52);
    obj->unk68 = NULL;
    obj->unk6C = NULL;
    obj->unkC.x = 0.0f;
    obj->unkC.y = 0.0f;
    obj->unkC.z = 0.0f;
    obj->unk30 = 1.0f;
    obj->unk0.x = obj->unk0.y = obj->unk0.z = 0.0f;
    obj->unk72 = D_80030C52;
    if (gWeaponInfo[type].unk54 != NULL) {
        obj->unk68 = create_model_instance(gWeaponInfo[type].unk54);
    }
    ai = gSavedActor = mem_block_alloc_zeroed(sizeof(Ai2830), 2, 0);
    gSavedActor->pos = obj->unk24;
    gSavedActor->unk40 = type;
    gSavedActor->unk3F = D_8007B0A8;
    gSavedActor->unk110 = 0;
    gSavedActor->unk6C = -1.0f;
    gSavedActor->unk3C = 2;
    gSavedActor->unk16 = -1;
    gSavedActor->unk20 = -1;
    gSavedActor->unk22 = -1;
    gSavedActor->unk24 = -2;
    gSavedActor->unk34 = -1;
    gSavedActor->unk5A = gWeaponInfo[type].unk4;
    gSavedActor->unk41 = gWeaponInfo[type].unk48;
    model = gWeaponInfo[type].unk58;
    if (model != NULL) {
        if (gActorObjectLookupTable[gWeaponInfo[type].unk68] == NULL) {
            gActorObjectLookupTable[gWeaponInfo[type].unk68] = read_streamed_entry_table(gGameArchive, gWeaponInfo[type].unk68 + 0x36);
            load_stream_entry_tables(gGameArchive, gWeaponInfo[type].unk66, gActorObjectLookupTable[gWeaponInfo[type].unk68], D_212038[type], model);
        }
        register_object_records_in_texture_table(model);
        anim = gSavedActor->unk10C = mem_block_alloc_zeroed(sizeof(Anim2830), 2, 0);
        anim->unk30 = gActorObjectLookupTable[gWeaponInfo[type].unk68];
        anim->unk34 = model;
        anim->unk0 = anim->unk2 = anim->unk4 = -1;
        anim->unk1C = anim->unk1A = anim->unk18 = 0;
        anim->unk1E = anim->unk20 = anim->unk22 = -1;
        anim->unk48 = lookup_remap_index_source(gWeaponInfo[type].unk4C, gWeaponInfo[type].unk64);
        remap_shape_indices(anim->unk48, obj->unk64);
        anim->unk3E = anim->unk48->count;
        anim->unk40 = mem_block_alloc_zeroed(anim->unk3E * 0x40, 2, 0);
        start_motion(obj, anim, 0, 0x14, 0, 2);
        update_object_rotation_matrix(obj);
        evaluate_animation_set(obj, anim);
        compute_model_bounding_center(anim, obj);
        obj->unk0.x = obj->unk24.x;
        obj->unk0.y = obj->unk24.y;
        obj->unk0.z = obj->unk24.z;
    }
    gSavedActor->unk3B = 1;
    if ((s32)flags < 0) {
        gSavedActor->unk48 |= 0x800;
    }
    if (script == NULL) {
        gSavedActor->unkC = NULL;
        gSavedActor->unk10 = NULL;
    } else {
        gSavedActor->unkC = script;
        gSavedActor->unk10 = script;
        gSavedActor->unk1A = gSavedActor->unk18 = gSavedActor->unk16 = *gSavedActor->unk10++;
        gSavedActor->unk3C = 3;
    }
    gSavedActor->unk51 = 3;
    gSavedActor->unk53 = random_next() % 10;
    gSavedActor->unk40 = type;
    gSavedActor->unk44 |= 0x8000102;
    gSavedActor->unk48 |= 0x40;
    if (flags & 0x80000) {
        gSavedActor->unk48 |= 0x80;
        gSavedActor->unk44 &= ~2;
        gSavedActor->unk44 |= 0x10;
        gSavedActor->unk44 &= ~0x8000000;
    }
    gSavedActor->unk38 = flags;
    obj->unk18.x = 0;
    obj->unk7E = 0xC;
    obj->unk6C = gSavedActor;
    obj->unk71 = gCurrentSoundGroup;
    switch (type) {
    case 0x2C:
        slot = 0;
        break;
    case 0x3D:
        slot = 1;
        break;
    case 0x1F:
        slot = 2;
        break;
    case 0:
        slot = 3;
        break;
    case 7:
        slot = 4;
        break;
    case 0x1E:
        slot = 5;
        break;
    default:
        slot = -1;
        break;
    }
    node = create_task(get_team_list_heads()[gSoundGroupIndex], obj, type, D_276424, 1);
    obj->unk88 = node;
    if (slot != -1) {
        D_8004EC90[slot] = node;
    }
    if (gWeaponInfo[type].unk5C != NULL) {
        gWeaponInfo[type].unk5C(obj);
    }
    if (find_level_spawn_arg(pos) == 0x7F) {
        gSavedActor = obj->unk6C;
        set_actor_active_flags(gSavedActor);
    }
    obj->unk78 = -1;
    update_object_rotation_matrix(obj);
    noop_post_spawn_actor_hook(ai, obj);
    return ai;
}
