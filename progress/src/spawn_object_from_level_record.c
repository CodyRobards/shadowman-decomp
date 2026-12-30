typedef struct {
    u8 pad00[4];
    f32 position[3];
    s32 rotationX;
    s32 rotationY;
    s32 handlerValue;
    s32 field1C;
    s32 typeId;
    s16 objectId;
} LevelObjectSpawnRecord;

typedef struct {
    s32 field00;
    s16 defId;
    u8 pad06[0x26];
} LevelSpawnDefRecord;

s32 spawn_object(f32 *, f32 *, s32, s32, s32, LevelSpawnDefRecord *);
u32 hash_string(u8 *);
s32 set_active_model(s32, s16, s32);

extern u8 D_20DC98[];
extern u8 D_20DCA8[];
extern s32 gObjectList;
extern s32 gLevelId;
extern LevelSpawnDefRecord *gLevelSpawnRecords;
extern s8 gAreaId;

/**
 * Spawn the object described by a level object record, using the level
 * spawn definition at spawnIndex in gLevelSpawnRecords (0x2C-byte
 * records; the s16 at +4 is the Def's model/shape id, -1 = none).
 * Copies the record's position (+4) and integer rotation (+0x10/+0x14,
 * yaw/pitch in degrees, converted to float) into spawn_object, then in
 * area 0x17 / level 4 skips spawning (returns 1) when the record's type
 * id (+0x20) hashes to one of two special name strings. Otherwise it
 * activates the record's model (+0x24) in mode 1 and, on success, calls
 * spawn_object with task type spawnIndex + 0x225 and this record's
 * spawn definition. Returns 1 when spawned (or deliberately skipped),
 * 0 when there is no spawn definition or the model cannot be activated.
 */
s32 spawn_object_from_level_record(LevelObjectSpawnRecord *record, s32 spawnIndex)
{
    f32 position[3];
    f32 rotation[3];

    if (gLevelSpawnRecords[spawnIndex].defId == -1) {
        return 0;
    }
    position[0] = record->position[0];
    position[1] = record->position[1];
    position[2] = record->position[2];
    rotation[0] = (f32)record->rotationX;
    rotation[1] = (f32)record->rotationY;
    rotation[2] = 0;
    if (gAreaId == 0x17) {
        if ((gLevelId == 4) && ((hash_string(D_20DC98) == record->typeId) || (hash_string(D_20DCA8) == record->typeId))) {
            return 1;
        }
        goto block_8;
    }
block_8:
    if (set_active_model(gObjectList, record->objectId, 1) != 0) {
        spawn_object(position, rotation, spawnIndex + 0x225, record->handlerValue, record->field1C, &gLevelSpawnRecords[spawnIndex]);
        return 1;
    }
}
