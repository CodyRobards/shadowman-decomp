/* machine draft (m2c) for gcc-2.7.2-kmc -G0 -mips3 -mgp32 -mfp32 -O2, tried by autopilot */
#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))
#define M2C_ERROR(desc) (0)
#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif

typedef struct { f32 minX; f32 maxX; f32 minY; f32 maxY; f32 minZ; f32 maxZ; } EventBox_2460;
typedef struct { f32 x; f32 y; f32 z; f32 radius; } EventCenterRadius_2460;
/* One zone-trigger record as read from the event stream (0x54 bytes); the
 * stream layout matches EventRecordSource in load_event_records_from_stream. */
typedef struct {
    s32 flags;
    s32 zoneId;
    s32 checkIndex;
    EventBox_2460 box;
    EventCenterRadius_2460 centerRadius;
    s32 preCheck0;
    s32 preCheck1;
    s32 checkArgs[6];
} StreamEventRecord;

s32 set_mem();
void sort_float_pairs(f32 *);
s16 stream_read_s16(s32);
s32 stream_read_u32(s32);
f32 stream_read_f32(s32);
void compute_box_center_and_radius(f32 *, f32 *);

/**
 * Reads one zone-trigger record from the event stream into record
 * (zeroed first). The stream order is: zone id and check-callback index
 * (s16s), flags, the two pre-check words, the six check argument words,
 * then the box bounds (mins, then maxes). Finally each axis pair of the
 * box is sorted ascending and the box centre/radius derived into
 * record->centerRadius.
 */
void read_event_record_from_stream(StreamEventRecord *record, s32 stream) {
    f32 *box;

    set_mem(record, 0, 0x54);
    record->zoneId = (s32)stream_read_s16(stream);
    record->flags = stream_read_u32(stream);
    record->checkIndex = (s32)stream_read_s16(stream);
    record->preCheck1 = (s32)stream_read_s16(stream);
    record->preCheck0 = (s32)stream_read_s16(stream);
    record->checkArgs[0] = stream_read_u32(stream);
    record->checkArgs[1] = stream_read_u32(stream);
    record->checkArgs[2] = stream_read_u32(stream);
    record->checkArgs[3] = stream_read_u32(stream);
    record->checkArgs[4] = stream_read_u32(stream);
    record->checkArgs[5] = stream_read_u32(stream);
    record->box.minX = stream_read_f32(stream);
    record->box.minY = stream_read_f32(stream);
    record->box.minZ = stream_read_f32(stream);
    record->box.maxX = stream_read_f32(stream);
    record->box.maxY = stream_read_f32(stream);
    box = &record->box.minX;
    record->box.maxZ = stream_read_f32(stream);
    sort_float_pairs(box);
    compute_box_center_and_radius(box, &record->centerRadius.x);
}
