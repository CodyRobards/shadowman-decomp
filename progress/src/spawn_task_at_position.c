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

void *mem_block_alloc_zeroed(M2C_UNK, M2C_UNK, M2C_UNK);     /* extern */
M2C_UNK create_task(s32, void *, M2C_UNK, M2C_UNK, s32); /* extern */
extern s32 D_8002D498;

typedef struct { s32 w[3]; } __repair_words3;
typedef struct { unsigned char pad_0[12]; short field_C; short field_E; short field_10; unsigned char pad_12[2]; int field_14; } __repair_record_temp_v0;
/**
 * Allocates a zeroed 0x18-byte entry, copies the position triple at the start of `position` into its
 * first three words, stores `value` at +0xC, `auxValue` at +0xE and `kind` at +0x10 (with a NULL
 * object pointer at +0x14), and appends it with create_task to the list headed by D_8002D498 - the
 * area-kind list that find_entry_at_body_by_kind matches on the kind at +0x10 and returns the value at
 * +0xC from, and find_nearest_object probes by the position at +0. Always returns 1. Called by
 * spawn_area_task_from_object_record with a position built from an object record's fields.
 */
s32 spawn_task_at_position(void *position, s32 value, s32 kind, s16 auxValue) {
    void *taskRecord;

    taskRecord = mem_block_alloc_zeroed(0x18, 2, 0);
    M2C_FIELD(taskRecord, __repair_words3 *, 0x0) = *(__repair_words3 *) ((s8 *) position + 0x0);
    ((__repair_record_temp_v0*)taskRecord)->field_E = auxValue;
    ((__repair_record_temp_v0*)taskRecord)->field_C = value;
    ((__repair_record_temp_v0*)taskRecord)->field_10 = kind;
    ((__repair_record_temp_v0*)taskRecord)->field_14 = 0;
    create_task(D_8002D498, taskRecord, 0, 0, 0x8000);
    return 1;
}

