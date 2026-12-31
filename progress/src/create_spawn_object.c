typedef struct 
{
  f32 x;
  f32 y;
  f32 z;
} SpawnVector;
typedef struct 
{
  s32 archive;
  s16 model;
  s16 resource;
  s32 effect;
  u8 pad0C[0xC];
  u16 flags;
  u8 pad1A[0x12];
} SpawnDefinition;
typedef struct 
{
  u16 *ids;
  u8 pad04[8];
} SpawnResources;
typedef struct 
{
  u8 pad00[8];
  s16 mode;
  u8 pad0A[0x2A];
} SpawnMode;
typedef struct 
{
  u8 pad00[0x3C];
  u16 flags;
} SpawnModel;
typedef struct SpawnObject SpawnObject;
typedef struct 
{
  u8 pad00[8];
  SpawnObject *owner;
  const SpawnDefinition *definition;
} SpawnNode;
struct SpawnObject
{
  u8 pad00[0xC];
  s32 unk0C;
  s32 unk10;
  s32 unk14;
  SpawnVector rotation;
  SpawnVector position;
  f32 unk30;
  u8 pad34[0x30];
  SpawnModel *model;
  s32 effect;
  s32 unk6C;
  u8 unk70;
  u8 unk71;
  s16 unk72;
  u8 pad74[6];
  s16 unk7A;
  u8 pad7C[2];
  u16 flags;
  s32 resource;
  s32 unk84;
  SpawnNode *node;
};
extern s32 gSoundGroupIndex;
extern const SpawnResources gModelTableRomDefs[];
extern const SpawnDefinition gActorInfoTable[];
extern const SpawnMode gLevels[];
extern char D_25B6C0[];
extern s32 gLoadedObject;
extern s32 gSpawnAcquireSlotC684[];
extern s32 gSpawnAcquireSlotC7C4[];
extern s32 gSpawnAcquireSlotC7D4[];
extern s32 gLevelId;
extern u16 gSlotModelEntryIds[];
typedef struct {
    u8 pad00[0x2C];
    u8 active[4];
    s32 mode[4];
    f32 elapsed[2];
    u8 unk48[2];
    s8 unk4A[2];
    u8 pad4C[0x20];
    f32 vec[2][4];
} SpawnGlobals;
extern SpawnGlobals gEffectState;
s32 lookup_texture_entry(s32, s16);
void register_model_cache_ref_by_index(u16, SpawnModel **);
void compute_shape_bounds(SpawnModel *, void *);
SpawnNode *create_task(s32 *, SpawnObject *, s32, void *, s32);
void *load_shape(s32, s32);
void update_object_rotation_matrix(SpawnObject *);
s32 create_model_instance(s32);
SpawnObject *alloc_object(void);
s32 **get_object_list_heads(void);
s32 acquireObject(s32);
s32 get_model(s32, f32);
SpawnNode *create_spawn_object(SpawnVector *position, SpawnVector *rotation, s32 type, s32 tag, s32 slot) {
    SpawnObject *obj;
    s32 resource = type;

    obj = alloc_object();
    obj->unk84 = 0;
    obj->position.x = position->x;
    obj->position.y = position->y;
    obj->position.z = position->z;
    obj->rotation.x = rotation->x;
    obj->rotation.y = rotation->y;
    obj->rotation.z = rotation->z;
    obj->unk0C = 0;
    obj->unk10 = 0;
    obj->unk14 = 0;
    obj->effect = 0;
    obj->unk6C = 0;
    obj->unk70 = 255;
    obj->unk72 = 0;
    switch (type) {
    case 7:
    case 25:
        obj->model = (SpawnModel *)get_model(4, 0.0f);
        obj->resource = acquireObject(gSpawnAcquireSlotC684[0]);
        resource = 4;
        gEffectState.elapsed[slot] = 0.0f;
        gEffectState.active[slot] = 1;
        gEffectState.unk48[slot] = 0;
        gEffectState.unk4A[slot] = -1;
        if (gLevels[gLevelId].mode == 1) {
            gEffectState.mode[slot] = 1;
        } else {
            gEffectState.mode[slot] = 0;
        }
        break;
    case 11:
        gEffectState.mode[slot] = 2;
        gEffectState.elapsed[slot] = 0.0f;
        gEffectState.unk48[slot] = 0;
        gEffectState.unk4A[slot] = -1;
        gEffectState.active[slot] = 0;
        resource = -1;
        gLoadedObject = obj->resource = lookup_texture_entry(gActorInfoTable[type].archive, gActorInfoTable[type].resource);
        obj->model = load_shape(gActorInfoTable[type].archive, gActorInfoTable[type].model);
        break;
    case 3:
        gEffectState.mode[slot] = 6;
        gEffectState.elapsed[slot] = 0.0f;
        gEffectState.unk48[slot] = 0;
        gEffectState.unk4A[slot] = -1;
        gEffectState.active[slot] = 0;
        resource = -1;
        gLoadedObject = obj->resource = lookup_texture_entry(gActorInfoTable[type].archive, gActorInfoTable[type].resource);
        obj->model = load_shape(gActorInfoTable[type].archive, gActorInfoTable[type].model);
        break;
    case 2:
        gEffectState.mode[slot] = 5;
        gEffectState.elapsed[slot] = 0.0f;
        gEffectState.unk48[slot] = 0;
        gEffectState.unk4A[slot] = -1;
        gEffectState.active[slot] = 0;
        gEffectState.vec[slot][0] = 0.0f;
        resource = -1;
        gLoadedObject = obj->resource = lookup_texture_entry(gActorInfoTable[type].archive, gActorInfoTable[type].resource);
        obj->model = load_shape(gActorInfoTable[type].archive, gActorInfoTable[type].model);
        break;
    case 30:
        gEffectState.elapsed[slot] = 0.0f;
        gEffectState.active[slot] = 1;
        gEffectState.unk48[slot] = 0;
        gEffectState.unk4A[slot] = -1;
        gEffectState.mode[slot] = 3;
        obj->model = (SpawnModel *)get_model(7, 0.0f);
        resource = -1;
        obj->resource = 0;
        gEffectState.vec[slot][0] = 2.0f;
        gEffectState.vec[slot][1] = 6.0f;
        break;
    case 18:
        gEffectState.mode[slot] = 4;
        gEffectState.elapsed[slot] = 0.0f;
        gEffectState.unk48[slot] = 0;
        gEffectState.unk4A[slot] = -1;
        gEffectState.active[slot] = 0;
        resource = -1;
        gLoadedObject = obj->resource = lookup_texture_entry(gActorInfoTable[type].archive, gActorInfoTable[type].resource);
        obj->model = load_shape(gActorInfoTable[type].archive, gActorInfoTable[type].model);
        break;
    case 10:
        gEffectState.mode[slot] = 7;
        gEffectState.elapsed[slot] = 0.0f;
        gEffectState.unk48[slot] = 0;
        gEffectState.unk4A[slot] = -1;
        gEffectState.active[slot] = 0;
        gEffectState.vec[slot][0] = 0.0f;
        gEffectState.vec[slot][1] = 0.0f;
        gEffectState.vec[slot][2] = 0.0f;
        gEffectState.vec[slot][3] = 0.0f;
        resource = -1;
        gLoadedObject = obj->resource = lookup_texture_entry(gActorInfoTable[type].archive, gActorInfoTable[type].resource);
        obj->model = load_shape(gActorInfoTable[type].archive, gActorInfoTable[type].model);
        break;
    case 29:
        gEffectState.mode[slot] = 8;
        gEffectState.elapsed[slot] = 0.0f;
        gEffectState.unk48[slot] = 0;
        gEffectState.unk4A[slot] = -1;
        gEffectState.active[slot] = 0;
        gEffectState.vec[slot][0] = 0.0f;
        gEffectState.vec[slot][1] = 0.0f;
        resource = -1;
        gLoadedObject = obj->resource = lookup_texture_entry(gActorInfoTable[type].archive, gActorInfoTable[type].resource);
        obj->model = load_shape(gActorInfoTable[type].archive, gActorInfoTable[type].model);
        break;
    case 12:
        gEffectState.elapsed[slot] = 0.0f;
        gEffectState.active[slot] = 1;
        gEffectState.unk48[slot] = 0;
        gEffectState.unk4A[slot] = -1;
        gEffectState.mode[slot] = 9;
        obj->model = (SpawnModel *)get_model(24, 0.0f);
        resource = 24;
        obj->resource = acquireObject(gSpawnAcquireSlotC7C4[0]);
        break;
    case 13:
        gEffectState.elapsed[slot] = 0.0f;
        gEffectState.active[slot] = 1;
        gEffectState.unk48[slot] = 0;
        gEffectState.unk4A[slot] = -1;
        gEffectState.mode[slot] = 10;
        obj->model = (SpawnModel *)get_model(25, 0.0f);
        resource = 25;
        obj->resource = acquireObject(gSpawnAcquireSlotC7D4[0]);
        break;
    default:
        resource = -1;
        gLoadedObject = obj->resource = lookup_texture_entry(gActorInfoTable[type].archive, gActorInfoTable[type].resource);
        obj->model = load_shape(gActorInfoTable[type].archive, gActorInfoTable[type].model);
        gEffectState.active[slot] = 0;
        break;
    }
    if (!(gActorInfoTable[type].flags & 0xC)) {
        obj->model->flags &= ~8;
    }
    obj->flags = gActorInfoTable[type].flags & ~1;
    obj->unk7A = tag;
    obj->unk30 = 1.0f;
    obj->unk71 = gSoundGroupIndex;
    if (gActorInfoTable[type].effect != 0) {
        obj->effect = create_model_instance(gActorInfoTable[type].effect);
    }
    compute_shape_bounds(obj->model, (u8 *)obj->model + 0xC);
    obj->unk71 = gSoundGroupIndex;
    update_object_rotation_matrix(obj);
    obj->node = create_task(get_object_list_heads()[gSoundGroupIndex], obj, type, D_25B6C0, 2);
    obj->node->definition = &gActorInfoTable[type];
    if (resource != -1) {
        gSlotModelEntryIds[slot] = *gModelTableRomDefs[resource].ids;
        register_model_cache_ref_by_index(gSlotModelEntryIds[slot], &obj->model);
        register_model_cache_ref_by_index(gSlotModelEntryIds[slot], &obj->node->owner->model);
    } else {
        gSlotModelEntryIds[slot] = 0xFFFF;
    }
    return obj->node;
}
