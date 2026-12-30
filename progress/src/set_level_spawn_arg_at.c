typedef struct { char pad0[0x24]; f32 x, y, z; } SpawnObjectDef;
typedef struct { s16 x, y, z; u8 type; s8 arg; u8 tex; u8 pad; } SpawnRecord;
SpawnObjectDef *find_object_by_id(s32, u8);
void register_spawn_at(f32 *, s32);
extern s32 gObjectList;
extern s32 gLevelId;
extern s16 gSpawnRecordTable;
#define RECS ((SpawnRecord *)&gSpawnRecordTable)

/**
 * Finds the level spawn record at pos for the current level's record type and sets its arg to
 * spawnArg, returning early; if none matches, registers a new spawn record at pos with that arg.
 * Called when an object is placed so its spawn point carries the arg. A record matches when the
 * position stored in its object definition plus the record's x/y/z offsets equals pos.
 */
void set_level_spawn_arg_at(f32 *pos, s32 spawnArg) {
    s32 posBits[3];
    s32 recordType = gLevelId;
    s32 recordCount;
    s32 index;

    posBits[0] = pos[0];
    posBits[1] = pos[1];
    posBits[2] = pos[2];
    recordCount = gSpawnRecordTable;
    switch (recordType) {
    case 1: recordType = 0x11; break;
    case 2: recordType = 0x12; break;
    case 3: recordType = 0x13; break;
    case 16: recordType = 0; break;
    }
    for (index = 1; index < recordCount; index++) {
        if (RECS[index].type == recordType) {
            SpawnObjectDef *objectDef = find_object_by_id(gObjectList, RECS[index].tex);

            if (posBits[0] == RECS[index].x + (s32)objectDef->x && posBits[1] == RECS[index].y + (s32)objectDef->y && posBits[2] == RECS[index].z + (s32)objectDef->z) {
                RECS[index].arg = spawnArg;
                return;
            }
        }
    }
    register_spawn_at(pos, spawnArg);
}
