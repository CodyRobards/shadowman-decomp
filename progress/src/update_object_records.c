extern s32 gObjectRecordCount;
struct E { s32 pad[3]; s32 x; s32 pad2[16]; };
extern struct E gObjectRecordTable[];
extern void dispatch_owner_record_tasks(s32);

void update_object_records(void) {
    s32 i;
    for (i = 0; i < gObjectRecordCount; i++) {
        if (gObjectRecordTable[i].x != 0) {
            dispatch_owner_record_tasks(gObjectRecordTable[i].x);
        }
    }
}

