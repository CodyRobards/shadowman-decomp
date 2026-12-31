typedef struct {
    s32 spawnScript;
    f32 pos[3];
    s32 rotX, rotY, flagsValue;
    char pad1C[3];
    u8 spawnArg;
    char pad20[4];
    s16 modelId;
} Obj;
s32 returns_one_stub_80273FF8();
void spawn_actor(f32 *, f32 *, s32, u32, s32, s32);
void set_active_model(s32, s32, s32);
extern s32 gObjectList;

/**
 * If the gate function returns 1 (its current stub always does), it makes the object's modelId
 * active, then spawns an actor at the object's position with rotation (rotX, rotY, 0), type
 * actorType & 0xFF, packed flags derived from flagsValue against the ROM float at 0x20DC58,
 * spawnScript and spawnArg, returning 1; otherwise it returns 0.
 */
s32 spawn_actor_from_object(Obj *object, s32 actorType) {
    f32 spawnPos[3];
    f32 spawnRot[3];

    if ((returns_one_stub_80273FF8() & 0xFF) == 1) {
        spawnPos[0] = object->pos[0];
        spawnPos[1] = object->pos[1];
        spawnPos[2] = object->pos[2];
        spawnRot[0] = (f32) object->rotX;
        spawnRot[1] = (f32) object->rotY;
        spawnRot[2] = 0;
        set_active_model(gObjectList, object->modelId, 1);
        {
            f32 romThreshold = *(f32 *)0x20DC58;
            spawn_actor(spawnPos, spawnRot, actorType & 0xFF, (u32)(!(romThreshold <= (f32) object->flagsValue) ? (s32)(f32) object->flagsValue : ((s32)((f32) object->flagsValue - romThreshold) | 0x80000000U)), object->spawnScript, object->spawnArg);
        }
        return 1;
    }
    return 0;
}
