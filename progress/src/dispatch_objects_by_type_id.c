typedef struct { u8 pad0[0x18]; s32 f18; s32 f1C; s32 f20; s32 f24; } Obj1428;
typedef struct { s32 id; s32 arg; void (*func)(Obj1428 *, s32); s32 val; } Ent1428;
extern Ent1428 gObjectTypeHandlerTable[0x280];
extern s32 D_80030C50;
extern s32 gLevelSpawnCount;
extern s32 *gLevelSpawnIds;
s32 spawn_object_from_level_record(void *, s32);

void dispatch_objects_by_type_id(s32 count, Obj1428 *obj) {
    s32 i;
    u32 j;
    s32 found;

    for (i = 0; i < count; i++, obj++) {
        found = 0;
        D_80030C50++;
        for (j = 0; j < sizeof(gObjectTypeHandlerTable) / sizeof(Ent1428); j++) {
            if (obj->f20 == gObjectTypeHandlerTable[j].id) {
                if (gObjectTypeHandlerTable[j].val != -1) {
                    obj->f18 = gObjectTypeHandlerTable[j].val;
                }
                if (gObjectTypeHandlerTable[j].func != 0) {
                    gObjectTypeHandlerTable[j].func(obj, gObjectTypeHandlerTable[j].arg);
                }
                found = 1;
                break;
            }
        }
        if (!found) {
            for (i = 0; i < gLevelSpawnCount; i++) {
                if (obj->f20 == gLevelSpawnIds[i]) {
                    spawn_object_from_level_record(obj, i);
                    break;
                }
            }
        }
    }
}

