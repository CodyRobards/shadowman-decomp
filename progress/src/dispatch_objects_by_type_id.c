typedef struct { u8 pad00[0x18]; s32 handlerValue; s32 field1C; s32 typeId; s32 field24; } LevelObjectRecord;
typedef struct { s32 typeId; s32 arg; void (*func)(LevelObjectRecord *, s32); s32 value; } ObjectTypeHandler;
extern ObjectTypeHandler gObjectTypeHandlerTable[0x280];
extern s32 D_80030C50;
extern s32 gLevelSpawnCount;
extern s32 *gLevelSpawnIds;
s32 spawn_object_from_level_record(void *, s32);
/**
 * Registers each of the count level object records by its type id
 * (+0x20), called from load_level_object_records. Bumps the object
 * counter at D_80030C50 for every record, then scans
 * gObjectTypeHandlerTable for an entry with a matching type id: on a
 * match, copies the entry's value into the record's +0x18 field unless
 * it is -1, and calls the entry's handler with that arg if one is set.
 * Records with no handler-table entry fall back to a search of
 * gLevelSpawnIds; the first match spawns the object from that level
 * spawn record. As in the original, the fallback search reuses the
 * outer loop variable i, clobbering the record index.
 */
void dispatch_objects_by_type_id(s32 count, LevelObjectRecord *record) {
    s32 i;
    u32 j;
    s32 found;

    for (i = 0; i < count; i++, record++) {
        found = 0;
        D_80030C50++;
        for (j = 0; j < sizeof(gObjectTypeHandlerTable) / sizeof(ObjectTypeHandler); j++) {
            if (record->typeId == gObjectTypeHandlerTable[j].typeId) {
                if (gObjectTypeHandlerTable[j].value != -1) {
                    record->handlerValue = gObjectTypeHandlerTable[j].value;
                }
                if (gObjectTypeHandlerTable[j].func != 0) {
                    gObjectTypeHandlerTable[j].func(record, gObjectTypeHandlerTable[j].arg);
                }
                found = 1;
                break;
            }
        }
        if (!found) {
            for (i = 0; i < gLevelSpawnCount; i++) {
                if (record->typeId == gLevelSpawnIds[i]) {
                    spawn_object_from_level_record(record, i);
                    break;
                }
            }
        }
    }
}
