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

s32 emit_textured_rect(void *, s32, f32, f32);           /* extern */
extern u8 gDisplayEntries[];

/**
 * Walks the node's display entries (starting at gDisplayEntries + node+2 index * 0x18, linked via
 * +0x14) and emits a textured rectangle for each type-0 entry, using the node's bytes at +4/+5 as the
 * texture width/height; returns the advanced display-list cursor.
 */
s32 emit_textured_display_list_entries(s32 gdl, void *node) {
    s32 gdlStart;

    void *entry;

    entry = (M2C_FIELD(node, u16 *, 2) * 0x18) + gDisplayEntries;
    gdlStart = gdl;
    if (entry != NULL) {
        do {
            if (M2C_FIELD(entry, u8 *, 0) == 0) {
                gdl = emit_textured_rect(entry, gdl, (f32) M2C_FIELD(node, u8 *, 4), (f32) M2C_FIELD(node, u8 *, 5));
            }
            entry = M2C_FIELD(entry, void **, 0x14);
        } while (entry != NULL);
    }
    return gdl;
}

