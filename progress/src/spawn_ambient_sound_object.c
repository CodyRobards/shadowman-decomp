typedef struct { f32 x, y, z; } Vec3f;
typedef struct {
    s32 f0;
    Vec3f pos;
    u8 pad10[0x14];
    s16 modelId;
} SpawnTemplate;
typedef struct {
    u8 pad0[0xC];
    s32 mC, m10, m14;
    s32 rotX, rotY, rotZ;
    Vec3f pos;
    s32 m30;
    u8 pad34[0x30];
    s32 m64;
    s32 m68, m6C;
    u8 m70, m71;
    u8 pad72[8];
    s16 m7A;
    s16 pad7C;
    s16 m7E;
    s32 m80, m84;
} SpawnedObject;
extern s32 gSoundGroupIndex;
extern s32 gObjectList;
extern s32 gLevelId;
s32 play_sound_at(Vec3f *, s32, s32);
s32 create_task(s32, SpawnedObject *, s32, s32, s32);
SpawnedObject *alloc_object(void);
s32 *get_sound_group_list_heads(void);
s32 flag_is_set(s32);
s32 set_active_model(s32, s32, s32);

/**
 * Spawn an ambient-sound object from a level template: allocate an
 * object, make the template's model active, and place the object at
 * the template position with the other fields zeroed (its +0x71 byte
 * takes the low byte of the template model id). In levels 12 and 14,
 * if the level's global flag (0x63 / 0x64) is set, just play sound
 * 0x10D at the object; otherwise create its driver task on the
 * current sound group's list. Returns 1.
 */
s32 spawn_ambient_sound_object(SpawnTemplate *spawnTemplate, s32 taskType) {
    SpawnedObject *obj;

    obj = alloc_object();
    set_active_model(gObjectList, spawnTemplate->modelId, 1);
    obj->pos.x = spawnTemplate->pos.x;
    obj->pos.y = spawnTemplate->pos.y;
    obj->pos.z = spawnTemplate->pos.z;
    obj->rotX = 0;
    obj->rotY = 0;
    obj->rotZ = 0;
    obj->mC = 0;
    obj->m10 = 0;
    obj->m14 = 0;
    obj->m64 = 0;
    obj->m80 = 0;
    obj->m84 = 0;
    obj->m68 = 0;
    obj->m6C = 0;
    obj->m30 = 0;
    obj->m71 = *(u8 *)((u8 *)spawnTemplate + 0x25);
    obj->m7E = 0;
    obj->m7A = 0;
    switch (gLevelId) {
    case 12:
        if (flag_is_set(0x63) != 0) {
            play_sound_at(&obj->pos, 0x7F, 0x10D);
        } else {
            create_task(get_sound_group_list_heads()[gSoundGroupIndex], obj, taskType, 0, 0x10000);
        }
        break;
    case 14:
        if (flag_is_set(0x64) != 0) {
            play_sound_at(&obj->pos, 0x7F, 0x10D);
        } else {
            create_task(get_sound_group_list_heads()[gSoundGroupIndex], obj, taskType, 0, 0x10000);
        }
        break;
    }
    return 1;
}
