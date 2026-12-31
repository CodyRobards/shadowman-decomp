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
 * For each of the four sub-pointers at offsets 8, 12, 16 and 20 in texture entry arg0, stores value
 * into that sub-object's offset-8 field when the sub-pointer is non-NULL (value is 0 when the entry is
 * freed).
 */
void update_texture_table_pointers(void *texture_entry, s32 value) {
    u32 index;
    void *sub_entry;
    void *cursor;

    cursor = texture_entry;
    index = 0;
    do {
        sub_entry = M2C_FIELD(cursor, void **, 8);
        if (sub_entry != NULL) {
            M2C_FIELD(sub_entry, s32 *, 8) = value;
        }
        index += 1;
        cursor += 4;
    } while (index < 4U);
}

