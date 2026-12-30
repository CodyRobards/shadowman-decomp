typedef struct { u8 pad[0x18]; s32 k; } S;
extern s32 gLevelId;
s32 flag_is_set(s32);
s32 spawn_object_from_record(S *, s32);

/**
 * Chooses the spawn type for a level record (kind field at +0x18, the same record
 * spawn_object_from_record consumes). Outside level 7 it always spawns type 0x28. In level 7, kinds
 * 1-3 spawn type 0x27 while their story flag (0x17/0x18/0x19 respectively) is still clear and fall
 * through to type 0x28 once it is set; kinds 4 and 5 also spawn 0x28, and any other kind spawns
 * nothing.
 */
s32 spawn_object_by_record_kind(S *record) {
    if (gLevelId == 7) {
        switch (record->k) {
        case 1:
            if (!flag_is_set(0x17)) return spawn_object_from_record(record, 0x27);
            break;
        case 2:
            if (!flag_is_set(0x18)) return spawn_object_from_record(record, 0x27);
            break;
        case 3:
            if (!flag_is_set(0x19)) return spawn_object_from_record(record, 0x27);
            break;
        case 4:
        case 5:
            break;
        default:
            return 0;
        }
    }
    return spawn_object_from_record(record, 0x28);
}

