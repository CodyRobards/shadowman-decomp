/* machine draft (m2c) for sn-n64-281 -G0 -mips3 -O2 -mgas -meb -mcpu=VR4300 -mhard-float -mfp64, tried by autopilot */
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

M2C_UNK send_message(s32, M2C_UNK, M2C_UNK);       /* extern */
M2C_UNK osViSwapBuffer(s32);                        /* extern */

/**
 * Finishes an SP task node (flags at +0x10): does nothing while the low flag bits are set; for a
 * type-1 task it swaps in the framebuffer at +4 when flag 0x10 is set, then (falling through for type
 * 2 as well) sends the completion message (id 1) to the message queue at +8 if that queue is non-null.
 */
void complete_sp_task(void *taskNode) {
    s32 flags;
    s32 messageQueue;
    s32 taskType;

    flags = M2C_FIELD(taskNode, s32 *, 0x10);
    if (!(flags & 3)) {
        taskType = *M2C_FIELD(taskNode, s32 **, 0);
        if (taskType == 1) {
            if (flags & 0x10) {
                osViSwapBuffer(M2C_FIELD(taskNode, s32 *, 4));
            }
            goto block_5;
        }
        if (taskType == 2) {
block_5:
            messageQueue = M2C_FIELD(taskNode, s32 *, 8);
            if (messageQueue != 0) {
                send_message(messageQueue, 0, 1);
            }
        }
    }
}

