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

M2C_UNK *allocate_list_node();                           /* extern */

/**
 * Allocates a task node and appends it after listTail (the end node found by create_task): links the
 * doubly-linked +0/+4 fields, stores the initial payload word at +8, handler word at +0x10, payload id
 * word (s16) at +0x14, zero at +0x16 and nodeSize at +0x18. Returns the new node, or NULL if
 * allocation failed.
 */
M2C_UNK *append_new_task_node(M2C_UNK *listTail, s32 initialPayloadWord, s32 payloadIdWord, s32 handlerWord, s32 nodeSize) {
    M2C_UNK *taskNode;

    taskNode = allocate_list_node();
    if (taskNode != NULL) {
        M2C_FIELD(taskNode, M2C_UNK **, 0) = listTail;
        M2C_FIELD(taskNode, M2C_UNK **, 4) = (M2C_UNK *) M2C_FIELD(listTail, M2C_UNK **, 4);
        *M2C_FIELD(listTail, M2C_UNK **, 4) = taskNode;
        M2C_FIELD(listTail, M2C_UNK **, 4) = taskNode;
        M2C_FIELD(taskNode, s16 *, 0x14) = payloadIdWord;
        M2C_FIELD(taskNode, s32 *, 8) = initialPayloadWord;
        M2C_FIELD(taskNode, s32 *, 0x10) = handlerWord;
        M2C_FIELD(taskNode, s16 *, 0x16) = 0;
        M2C_FIELD(taskNode, s32 *, 0x18) = nodeSize;
    }
    return taskNode;
}
