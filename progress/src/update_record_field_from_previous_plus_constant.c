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

/**
 * Sets the float field at +0x0C of a record to the float at +0x08 plus the constant stored at
 * 0x202964. Called by load_object_records in its second pass over records whose remapped type is 12.
 */
void update_record_field_from_previous_plus_constant(void *record) {
    M2C_FIELD(record, f32 *, 0xC) = (f32) (M2C_FIELD(record, f32 *, 8) + *(f32 *)0x202964);
}

