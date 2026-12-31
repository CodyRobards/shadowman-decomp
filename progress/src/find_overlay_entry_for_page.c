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

extern M2C_UNK gPageNodeListHead;

/**
 * Walks the TLB page-group list headed by the gPageNodeListHead sentinel and returns the group whose
 * page range [basePage, basePage+pageCount) contains pageNumber, or NULL if no group covers it.
 */
M2C_UNK *find_overlay_entry_for_page(u32 pageNumber) {
    M2C_UNK *node;
    u16 basePage;

    node = &gPageNodeListHead;
    if (&gPageNodeListHead != NULL) {
loop_1:
        basePage = M2C_FIELD(node, u16 *, 4);
        if ((pageNumber < basePage) || (pageNumber >= (u32) (basePage + M2C_FIELD(node, u16 *, 6)))) {
            node = M2C_FIELD(node, M2C_UNK **, 0);
            if (node != NULL) {
                goto loop_1;
            }
        }
    }
    return node;
}

