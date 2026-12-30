typedef struct { char pad0[0x24]; f32 x, y, z; } SpawnReferenceObject;
typedef struct { s16 x, y, z; u8 type; u8 arg; u8 tex; u8 pad; } LevelSpawnRecord;
typedef struct { u8 b0, b1, b2, referenceObjectId; } LevelSpawnHeader;
SpawnReferenceObject *find_object_by_id(s32, s32);
s32 find_level_spawn_arg(f32 *);
extern LevelSpawnHeader *gCurrentLevel;
extern s32 gObjectList;
extern s32 gLevelId;
extern u16 gSpawnRecordTable;
#define RECS ((LevelSpawnRecord *)&gSpawnRecordTable)

/**
 * Register a level spawn point at pos, unless that exact spot is already
 * in the spawn table (find_level_spawn_arg finds it). The new record at
 * the end of the table stores pos as an s16 offset from the level's
 * reference object, that object's id, a record type remapped from the
 * level id (levels 1/2/3 become 0x11/0x12/0x13, level 16 becomes 0), and
 * the caller-supplied spawn argument.
 */
void register_spawn_at(f32 *pos, s32 spawnArg) {
    s32 type = gLevelId;

    if (find_level_spawn_arg(pos) == -1) {
        u16 previousCount = gSpawnRecordTable++;
        u8 referenceObjectId = gCurrentLevel->referenceObjectId;
        s32 recordIndex = (s16)previousCount;
        SpawnReferenceObject *referenceObject = find_object_by_id(gObjectList, referenceObjectId);

        RECS[recordIndex].x = (s32)pos[0] - (s32)referenceObject->x;
        RECS[recordIndex].y = (s32)pos[1] - (s32)referenceObject->y;
        RECS[recordIndex].z = (s32)pos[2] - (s32)referenceObject->z;
        RECS[recordIndex].tex = referenceObjectId;
        switch (gLevelId) {
        case 1: type = 0x11; break;
        case 2: type = 0x12; break;
        case 3: type = 0x13; break;
        case 16: type = 0; break;
        }
        RECS[recordIndex].type = type;
        RECS[recordIndex].arg = spawnArg;
    }
}
