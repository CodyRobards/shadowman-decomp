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
void *mem_block_alloc_zeroed(s32, s32, s32);
void create_task(s32 *, s32, s32, s32, s32);
extern s32 D_8002D494;
typedef struct { s32 w[3]; } __repair_words3;
typedef struct { unsigned char pad_0[12]; f32 field_C; s16 field_10; s16 field_12; s16 field_14; } __repair_record_temp_v0;
/**
 * Allocates a zeroed 0x1C-byte task record, copies the three-float position into it, stores the float
 * at +0xC and the three shorts at +0x10/+0x12/+0x14 (modelId is the caller's s16 at +0x24, also passed
 * to set_active_model by the caller), queues it with create_task on the list headed at D_8002D494, and
 * always returns 1. Called by set_active_model_and_spawn_queued_task from an object record's position fields.
 */
s32 spawn_queued_object_task(void *position, s16 value10, s16 value14, s16 modelId, f32 floatValue) {
    void *taskRecord;
    taskRecord = mem_block_alloc_zeroed(0x1C, 2, 0);
    *(__repair_words3 *)taskRecord = *(__repair_words3 *)position;
    ((__repair_record_temp_v0*)taskRecord)->field_12 = modelId;
    ((__repair_record_temp_v0*)taskRecord)->field_10 = value10;
    ((__repair_record_temp_v0*)taskRecord)->field_14 = value14;
    ((__repair_record_temp_v0*)taskRecord)->field_C = floatValue;
    create_task((s32 *)D_8002D494, (s32)taskRecord, 0, 0, 0x8000);
    return 1;
}
