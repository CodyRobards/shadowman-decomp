typedef struct {
    s32 dataWord0;
    s32 dataWord1;
    f32 boundMinX;
    f32 boundMaxX;
    f32 boundMinY;
    f32 boundMaxY;
    f32 boundMinZ;
    f32 boundMaxZ;
} EvtRec;

s32 init_stream_reader(s32 *, s32);
void close_stream(s32);
void sort_float_pairs(f32 *);
s16 stream_read_s16(s32);
s32 stream_read_u32(s32);
f32 stream_read_f32(s32);
void create_task();
s32 *get_sound_group_list_heads();
extern char D_2D2A50[];
extern EvtRec gLevelEventRecords[];

/**
 * Loads the level's event file (magic "Evtt" + version "v002") and turns
 * each record into a task. Every record carries a bounding box (stored
 * min corner then max corner in the file, kept interleaved min/max per
 * axis and sorted so min <= max); sort_float_pairs fixes the ordering.
 * The record's task id selects the task table entry it is created on,
 * with a 0x800-byte task stack. File fields that are read but not stored
 * are kept as plain reads to advance the stream. Returns 0.
 */
s32 load_level_events(s32 *streamBase, s16 fileId)
{
    s32 stream;
    s32 result;
    s32 i;
    s32 recordCount;
    s32 taskId;

    result = 0;
    stream = init_stream_reader(streamBase, fileId);
    if (stream != 0) {
        if ((stream_read_u32(stream) == 0x45657674) && (stream_read_u32(stream) == 0x76303032)) {
            recordCount = stream_read_s16(stream);
            for (i = 0; i < recordCount; i++) {
                taskId = stream_read_s16(stream);
                stream_read_u32(stream);
                stream_read_s16(stream);
                stream_read_s16(stream);
                stream_read_s16(stream);
                gLevelEventRecords[i].dataWord0 = stream_read_u32(stream);
                gLevelEventRecords[i].dataWord1 = stream_read_u32(stream);
                stream_read_u32(stream);
                stream_read_u32(stream);
                stream_read_u32(stream);
                stream_read_u32(stream);
                gLevelEventRecords[i].boundMinX = stream_read_f32(stream);
                gLevelEventRecords[i].boundMinY = stream_read_f32(stream);
                gLevelEventRecords[i].boundMinZ = stream_read_f32(stream);
                gLevelEventRecords[i].boundMaxX = stream_read_f32(stream);
                gLevelEventRecords[i].boundMaxY = stream_read_f32(stream);
                gLevelEventRecords[i].boundMaxZ = stream_read_f32(stream);
                sort_float_pairs(&gLevelEventRecords[i].boundMinX);
                create_task(get_sound_group_list_heads()[taskId], &gLevelEventRecords[i], 0, D_2D2A50, 0x800);
            }
        }
        close_stream(stream);
    }
    return result;
}
