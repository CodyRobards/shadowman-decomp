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

M2C_UNK init_object_and_create_task(f32 *, f32 *, M2C_UNK, s32, s32); /* extern */
M2C_UNK set_active_model(s32, s16, M2C_UNK);           /* extern */
extern s32 gObjectList;

/**
 * Table-dispatched spawner variant: copy the record's position (+0x04)
 * into a local vector and its integer rotation pair (+0x10/+0x14,
 * converted to float, z = 0) into another, make the record's modelId
 * (+0x24) the active model (mode 1), then hand both vectors plus the
 * caller's task argument and the record words at +0x18/+0x1C to
 * init_object_and_create_task. Always returns 1.
 */
s32 spawn_task_object_from_record(ObjectSpawnTaskRecord *record, M2C_UNK taskArgument) {
    f32 spawnPosition[3];
    f32 spawnRotation[3];

    spawnPosition[0] = record->position[0];
    spawnPosition[1] = record->position[1];
    spawnPosition[2] = record->position[2];
    spawnRotation[0] = (f32) record->rotationX;
    spawnRotation[1] = (f32) record->rotationY;
    spawnRotation[2] = 0;
    set_active_model(gObjectList, record->modelId, 1);
    init_object_and_create_task(spawnPosition, spawnRotation, taskArgument, record->field18, record->field1C);
    return 1;
}
