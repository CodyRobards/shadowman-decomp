s32 create_task();
void *alloc_object();
void free_object();
s32 get_sound_group_list_heads();
s32 find_object_spawn_arg();
s32 set_active_model();
extern char D_229320[];
extern s32 gSoundGroupIndex;
extern s32 gObjectList;

typedef struct { u8 pad00[4]; f32 posX, posY, posZ; u8 pad10[0xE]; u16 field1E; u8 pad20[4]; s16 modelId; } SpawnSourceDef;
typedef struct { u8 pad00[0xC]; f32 field0C, field10; u8 pad14[0x10]; f32 posX, posY, posZ; u8 pad30[0x41]; u8 field71; u8 pad72[0xA]; u16 field7C; u8 pad7E[10]; s32 taskHandle; } SpawnedTaskObject;

/**
 * Spawn one object from a spawn definition and start its task routine
 * (D_229320). Activates the def's model, copies its position and fields
 * into a newly allocated object, and frees/returns 0 if the object is
 * already in the spawn list (find_object_spawn_arg != -1); otherwise
 * creates the task, stores its handle, and returns 1.
 */
s32 create_spawned_object_task(SpawnSourceDef *spawnDef, s32 taskArg) {
    SpawnedTaskObject *obj;
    obj = alloc_object();
    set_active_model(gObjectList, spawnDef->modelId, 1);
    obj->field71 = *((u8 *)spawnDef + 0x25);
    obj->field7C = spawnDef->field1E;
    obj->posX = spawnDef->posX;
    obj->posY = spawnDef->posY;
    obj->posZ = spawnDef->posZ;
    if (find_object_spawn_arg(obj) != -1) {
        free_object(obj);
        return 0;
    }
    obj->field0C = *(s32 *)((u8 *)spawnDef + 0x18);
    obj->field10 = *(s32 *)((u8 *)spawnDef + 0x18);
    obj->taskHandle = create_task(*(s32 *)(uintptr_t)((gSoundGroupIndex * 4) + get_sound_group_list_heads()), obj, taskArg, D_229320, 0x20000);
    return 1;
}
