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

extern M2C_UNK gObjectTypeTable;

/**
 * Scene-reload cleanup (called by reload_current_scene): walks the 20 entries of gObjectTypeTable (5
 * words each); for each entry with an object at +8, unless bit 2 of the flags word at +0x3C of the
 * object's sub-object (+0x64) is set, zeroes the sub-object's three s16 fields at +0xC, +0xE and
 * +0x10.
 */
void clear_object_type_subobject_fields(void) {
    M2C_UNK *tableBase;
    M2C_UNK *var_a1;
    s32 entryIndex;
    void *subObject;
    void *object;

    entryIndex = 0;
    for (; entryIndex < 20; entryIndex++) {
        tableBase = &gObjectTypeTable;
        object = M2C_FIELD(((tableBase) + entryIndex * 5), void **, 8);
        if (object != NULL) {
            subObject = M2C_FIELD(object, void **, 0x64);
            if (!(M2C_FIELD(subObject, u16 *, 0x3C) & 4)) {
                M2C_FIELD(subObject, s16 *, 0xC) = 0;
                M2C_FIELD(M2C_FIELD(object, void **, 0x64), s16 *, 0xE) = 0;
                M2C_FIELD(M2C_FIELD(object, void **, 0x64), s16 *, 0x10) = 0;
            }
        }
    }
}

