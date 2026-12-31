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

extern void *gFreeObjectList;

/**
 * Pushes an object onto the free-object list: its field at +0x88 (next-free link) takes the old head
 * gFreeObjectList, which then becomes this object.
 */
void free_object(void *obj) {
    void *prev_head;

    prev_head = gFreeObjectList;
    gFreeObjectList = obj;
    M2C_FIELD(obj, void **, 0x88) = prev_head;
}

