/* Zone trigger (0x5C bytes): header words, then the trigger box
 * (min/max per axis, at +0x10), then the rest of the record. */
typedef struct { char pad[0x10]; f32 minX, maxX, minY, maxY, minZ, maxZ; char pad2[0x5C-0x28]; } ZoneTriggerNode;
/* Object stream record: flags word, then the same six box bounds
 * (sorted ascending by read_stream_record), at +0x04. */
typedef struct { int flags; f32 minX, maxX, minY, maxY, minZ, maxZ; } ObjectRecordBox;
extern s32 gZoneTriggerCount;
extern ZoneTriggerNode gZoneTriggers[];

/**
 * Returns the first zone trigger whose box matches the object record's box
 * exactly on all six bounds, or NULL if none does. load_object_records uses
 * it to link each streamed object record to the trigger it belongs to.
 */
ZoneTriggerNode *find_matching_zone_trigger(ObjectRecordBox *record) {
    s32 index;
    for (index = 0; index < gZoneTriggerCount; index++) {
        ZoneTriggerNode *trigger = &gZoneTriggers[index];
        if (trigger->minX == record->minX && trigger->maxX == record->maxX && trigger->minY == record->minY && trigger->maxY == record->maxY && trigger->minZ == record->minZ && trigger->maxZ == record->maxZ) {
            return trigger;
        }
    }
    return 0;
}
