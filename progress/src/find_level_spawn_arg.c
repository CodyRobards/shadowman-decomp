typedef struct { char pad0[0x24]; f32 x, y, z; } FoundObject;
typedef struct { s16 x, y, z; u8 type; s8 arg; u8 tex; u8 pad; } SpawnRecord;
FoundObject *find_object_by_id(s32, u8);
extern s32 gObjectList;
extern s32 gLevelId;
extern s32 D_80031110;
extern s16 gSpawnRecordTable;
#define RECS ((SpawnRecord *)&gSpawnRecordTable)

/**
 * Finds the spawn argument at the given position for this level.
 * The level id is first remapped to a spawn-record type (1->0x11,
 * 2->0x12, 3->0x13, 16->0; other levels keep their id as the type).
 * Records are scanned from index 1; for each record of the wanted type,
 * the object named by its tex byte is looked up in gObjectList, and if
 * the object's position (truncated to s32) plus the record's s16 x/y/z
 * offset equals the target position, the record's arg byte is returned.
 * D_80031110 is set to the current record index each iteration.
 * Returns -1 when no record matches.
 */
s32 find_level_spawn_arg(f32 *pos) {
    s32 posInt[3];
    s32 wantedType = gLevelId;
    s32 count;
    s32 i;

    posInt[0] = pos[0];
    posInt[1] = pos[1];
    posInt[2] = pos[2];
    count = gSpawnRecordTable;
    switch (wantedType) {
    case 1: wantedType = 0x11; break;
    case 2: wantedType = 0x12; break;
    case 3: wantedType = 0x13; break;
    case 16: wantedType = 0; break;
    }
    for (i = 1; i < count; i++) {
        D_80031110 = i;
        if (RECS[i].type == wantedType) {
            FoundObject *foundObject = find_object_by_id(gObjectList, RECS[i].tex);

            if (posInt[0] == RECS[i].x + (s32)foundObject->x && posInt[1] == RECS[i].y + (s32)foundObject->y && posInt[2] == RECS[i].z + (s32)foundObject->z) {
                return RECS[i].arg;
            }
        }
    }
    return -1;
}
