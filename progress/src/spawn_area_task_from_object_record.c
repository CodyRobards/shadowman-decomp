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

s32 spawn_task_at_position(f32 *, u16, s32, s16);            /* extern */

/**
 * Behaviour handler called through a table (no direct callers):
 * spawns an area-kind task at the object record's world position
 * (record +4/+8/+0xC), with the u16 reached through the pointer at
 * record +0 as the task value, the low 16 bits of `kind` (the
 * dispatcher's argument) as the task kind, and the record's s16 at
 * +0x24 as its aux value. Returns nonzero (the spawn result's low
 * byte) when the task was queued.
 */
s32 spawn_area_task_from_object_record(S_func_8026194C_arg0 *record, s32 kind) {
    f32 position[3];

    position[0] = record->position[0];
    position[1] = record->position[1];
    position[2] = record->position[2];
    return (spawn_task_at_position(position, *record->valueSource, kind & 0xFFFF, record->auxValue) & 0xFF) != 0;
}
