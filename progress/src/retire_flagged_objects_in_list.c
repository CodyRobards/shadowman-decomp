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

M2C_UNK retire_actor(M2C_UNK *);                   /* extern */

/**
 * Walks the singly linked object list headed by listHead (next pointer at +0) and retires every
 * flagged type-2 object: a node whose word at +0x18 is 2 and whose flag word at +0x16 is already 0x10
 * is passed to retire_actor, which moves it to the immediate-retire or destroy queue. Because retiring
 * unlinks the node, the scan restarts from the list head after each retirement. Called by
 * apply_stream_flag_bytes_to_objects for every per-model list and the default list after applying FLGS
 * stream flag bytes.
 */
void retire_flagged_objects_in_list(M2C_UNK *listHead) {
    M2C_UNK *node;

    node = listHead;
    node = *node;
    if (node != NULL) {
        do {
            if ((M2C_FIELD(node, s32 *, 0x18) == 2) && (M2C_FIELD(node, s16 *, 0x16) == 0x10)) {
                retire_actor(node);
                node = listHead;
            }
            node = *node;
        } while (node != NULL);
    }
}

