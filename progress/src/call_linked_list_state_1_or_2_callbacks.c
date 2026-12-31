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
 * Walks a singly linked list (next pointer at +0x00) and, for each node whose state word at +0x18 is 1
 * or 2, calls the node's callback at +0x10 (if non-NULL) with the node itself. This is the filtered
 * counterpart of call_linked_list_callbacks, used for object/team lists whose model is not loaded.
 */
void call_linked_list_state_1_or_2_callbacks(void *listHead) {
    M2C_UNK (*temp_v0)(void *);
    s32 state;
    void *temp_s0;
    void *node;

    node = listHead;
    if (node != NULL) {
        do {
            state = M2C_FIELD(node, s32 *, 0x18);
            temp_s0 = M2C_FIELD(node, void **, 0);
            if ((state < 3)) {
                if ((state > 0)) {
                    temp_v0 = M2C_FIELD(node, M2C_UNK (**)(void *), 0x10);
                    if (temp_v0 != NULL) {
                        temp_v0(node);
                    }
                }
            }
            node = temp_s0;
        } while (node != NULL);
    }
}

