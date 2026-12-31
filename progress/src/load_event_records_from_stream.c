/* A trigger box: three min/max pairs (one per axis), each pair sorted
 * ascending by read_event_record_from_stream. */
typedef struct { f32 minX; f32 maxX; f32 minY; f32 maxY; f32 minZ; f32 maxZ; } ZoneTriggerBox;
/* Box centre plus its radius (half the box diagonal). */
typedef struct { f32 x; f32 y; f32 z; f32 radius; } ZoneTriggerCenterRadius;
/* One record as read from the event stream (0x54 bytes): flags, zone id and
 * check-callback index as s16s in the stream, the box bounds, the derived
 * centre/radius, two words passed on before the callback, and its six
 * argument words. */
typedef struct {
    s32 flags; s32 zoneId; s32 checkIndex; ZoneTriggerBox box; ZoneTriggerCenterRadius centerRadius;
    s32 preCheck0; s32 preCheck1;
    s32 checkArgs[6];
} EventRecordSource;
/* A zone trigger as stored in gZoneTriggers (0x5C bytes): the stream record's
 * fields laid out for update_object_zone_triggers, with state and the
 * referencing-object count starting at zero and the callback pointer
 * (resolved through gZoneTriggerChecks) at +0x40. */
typedef struct {
    s32 flags; s32 state; s32 objectCount; s32 zoneId; ZoneTriggerBox box; ZoneTriggerCenterRadius centerRadius;
    s32 preCheck0; s32 preCheck1;
    s32 check; s32 checkArgs[6];
} ZoneTriggerRecord;
extern s32 gZoneTriggerCount;
extern s32 gZoneTriggerChecks[];
extern ZoneTriggerRecord gZoneTriggers[];
s32 open_event_stream(s32, s16);
s16 stream_read_s16(s32);
void read_event_record_from_stream(void *, s32);
s8 *set_mem(s8 *, s8, s32);
s32 close_stream(void *);

/**
 * Loads zone triggers from an event stream into the end of gZoneTriggers.
 * Opens the stream named by the owner (path/index at +0x10/+0x14, checked
 * against the 'Evet'/'v002' header by open_event_stream); if it opens, reads
 * the record count from the stream, extends gZoneTriggerCount by it, and
 * converts each streamed record into a trigger (state cleared, zone copied,
 * callback resolved from gZoneTriggerChecks). Stores the gZoneTriggers base
 * (or NULL when the stream did not open) in the owner at +0x8.
 */
void load_event_records_from_stream(void *owner) {
    EventRecordSource source;
    ZoneTriggerRecord *triggers;
    ZoneTriggerRecord *trigger;
    s32 stream;
    s32 index;

    triggers = NULL;
    *(ZoneTriggerRecord **)((s8 *)owner + 8) = NULL;
    stream = open_event_stream(*(s32 *)((s8 *)owner + 0x10), *(s16 *)((s8 *)owner + 0x14));
    if (stream != 0) {
        index = gZoneTriggerCount;
        gZoneTriggerCount += stream_read_s16(stream);
        triggers = gZoneTriggers;
        for (; index < gZoneTriggerCount; index++) {
            read_event_record_from_stream(&source, stream);
            trigger = &gZoneTriggers[index];
            set_mem((s8 *)trigger, 0, 0x54);
            trigger->flags = source.flags;
            trigger->state = 0;
            trigger->zoneId = source.zoneId;
            trigger->box = source.box;
            trigger->centerRadius = source.centerRadius;
            trigger->preCheck1 = source.preCheck1;
            trigger->preCheck0 = source.preCheck0;
            trigger->check = gZoneTriggerChecks[source.checkIndex];
            trigger->checkArgs[0] = source.checkArgs[0];
            trigger->checkArgs[1] = source.checkArgs[1];
            trigger->checkArgs[2] = source.checkArgs[2];
            trigger->checkArgs[3] = source.checkArgs[3];
            trigger->checkArgs[4] = source.checkArgs[4];
            trigger->checkArgs[5] = source.checkArgs[5];
        }
        close_stream((void *)stream);
    }
    *(ZoneTriggerRecord **)((s8 *)owner + 8) = triggers;
}
