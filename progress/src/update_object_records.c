extern s32 gObjectRecordCount;
extern ObjectRecordEntry gObjectRecordTable[];
extern void dispatch_owner_record_tasks(s32);

/**
 * Run each object record owner's pending record tasks once per frame:
 * walk gObjectRecordTable[0..gObjectRecordCount) and, for every entry
 * with a nonzero owner (+0xC), call dispatch_owner_record_tasks on that
 * owner (its head-mark check keeps a shared owner's list from being
 * dispatched twice). Called from update_frame_phase2.
 */
void update_object_records(void) {
    s32 recordIndex;
    for (recordIndex = 0; recordIndex < gObjectRecordCount; recordIndex++) {
        if (gObjectRecordTable[recordIndex].owner != 0) {
            dispatch_owner_record_tasks(gObjectRecordTable[recordIndex].owner);
        }
    }
}
