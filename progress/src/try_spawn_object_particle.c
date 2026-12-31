typedef struct { f32 x, y, z; } V2844;
typedef struct { s32 f0; f32 x, y, z; s32 dirX, dirY; s32 f18; s32 f1C; s32 nameHash; s16 modelId; } O2844;
typedef struct { V2844 pos; s32 fC; s32 particle; s32 f14; s32 f18; } M2844;
M2844 *mem_block_alloc_zeroed(s32, s32, s32);
void create_task(s32, void *, s32, void *, s32);
void refresh_global_stage_from_flags(void);
s32 hash_string(void *);
s32 spawn_particle_with_sound(void *, f32);
void set_active_model(s32, s32, s32);
extern u8 D_20DD14[];
extern u8 D_253024[];
extern s32 D_8002D490;
extern s32 gGlobalStage;
extern s32 gObjectList;

/* Object message handler: always returns 1. On message 0xD whose expected-name
 * hash (hash_string of the fixed string at D_20DD14) matches this object's
 * nameHash, refreshes the flag-derived value gGlobalStage (from global flags
 * 0x84-0x89) and, when that value is below the object's f1C, spawns a particle
 * at the object position (scale 2.5). If a particle was spawned, allocates a
 * 0x1C-byte event holding the position, the particle, and the object's f18/f1C,
 * and queues it as a task with the callback address D_253024. */
s32 try_spawn_object_particle(O2844 *obj, s32 msg) {
    V2844 position;
    V2844 direction;
    s32 spawned;
    void *taskCallback;
    s32 particle;
    M2844 *eventData;

    set_active_model(gObjectList, obj->modelId, 1);
    spawned = 0;
    taskCallback = 0;
    position.x = obj->x;
    position.y = obj->y;
    position.z = obj->z;
    direction.x = obj->dirX;
    direction.y = obj->dirY;
    direction.z = 0;
    if (msg == 0xD && hash_string(D_20DD14) == obj->nameHash) {
        refresh_global_stage_from_flags();
        if (gGlobalStage < obj->f1C) {
            particle = spawn_particle_with_sound(&position, 2.5f);
            taskCallback = D_253024;
            spawned = particle != 0;
        }
    }
    if (spawned) {
        eventData = mem_block_alloc_zeroed(0x1C, 2, 0);
        eventData->pos = position;
        eventData->particle = particle;
        eventData->f14 = obj->f18;
        eventData->f18 = obj->f1C;
        create_task(D_8002D490, eventData, 0, taskCallback, 0);
    }
    return 1;
}
