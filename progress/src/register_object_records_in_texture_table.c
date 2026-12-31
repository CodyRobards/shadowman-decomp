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

s32 ensure_obj_registered_in_texture_table();

/**
 * Register every object record in a null-terminated array in the texture table: walk the 12-byte
 * records (stride 0xC) from records, calling ensure_obj_registered_in_texture_table on each, until a
 * record whose first word is 0 marks the end. Called by spawn_actor/camera/level setup for a model's
 * object list before it is used.
 */
void register_object_records_in_texture_table(s32 *records) {
    char *record;

    record = records;
    if (*(s32 *)record != 0) {
        do {
            ensure_obj_registered_in_texture_table(record);
            record += 0xC;
        } while (*(s32 *)record != 0);
    }
}

