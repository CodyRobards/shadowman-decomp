s32 create_task();
void *alloc_object();
void free_object();
s32 get_sound_group_list_heads();
s32 find_object_spawn_arg();
s32 set_active_model();
extern char D_24F54C[];
extern s32 gSoundGroupIndex;
extern s32 gObjectList;
typedef struct {
    u8 pad00[4];
    f32 posX;
    f32 posY;
    f32 posZ;
    u8 pad10[0xA];
    u16 unk1A;
    u8 pad1C[2];
    u16 unk1E;
    u8 pad20[4];
    s16 modelId;
} ObjectSpawnDef;
typedef struct {
    u8 pad00[0xC];
    f32 unk0C;
    f32 unk10;
    u8 pad14[0x10];
    f32 posX;
    f32 posY;
    f32 posZ;
    u8 pad30[0x41];
    u8 unk71;
    u8 pad72[8];
    u16 unk7A;
    u16 unk7C;
    u8 pad7E[0xA];
    s32 task;
} SpawnedObject;
/**
 * Spawn one object of this type from its spawn definition and start its
 * task routine (D_24F54C). Returns 1 if the task was created. If the object
 * is already in the level spawn list (find_object_spawn_arg != -1), the
 * freshly allocated object is freed instead and 0 is returned.
 */
s32 spawn_unique_object_task(ObjectSpawnDef *spawnDef, s32 taskArg) {
    SpawnedObject *obj;
    obj = alloc_object();
    set_active_model(gObjectList, spawnDef->modelId, 1);
    obj->unk71 = *((u8 *)spawnDef + 0x25);
    obj->unk7A = spawnDef->unk1A;
    obj->unk7C = spawnDef->unk1E;
    obj->posX = spawnDef->posX;
    obj->posY = spawnDef->posY;
    obj->posZ = spawnDef->posZ;
    if (find_object_spawn_arg(obj) != -1) {
        free_object(obj);
        return 0;
    }
    obj->unk0C = *(s32 *)((u8 *)spawnDef + 0x18);
    obj->unk10 = *(s32 *)((u8 *)spawnDef + 0x18);
    obj->task = create_task(*(s32 *)(uintptr_t)((gSoundGroupIndex * 4) + get_sound_group_list_heads()), obj, taskArg, D_24F54C, 0x20000);
    return 1;
}
