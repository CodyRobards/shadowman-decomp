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

M2C_UNK receive_message(M2C_UNK *, M2C_UNK, M2C_UNK); /* extern */
extern s32 gPendingRspTaskCount;
extern s8 gCurrentViewChanged;
extern M2C_UNK gRspTaskDoneQueue;

/**
 * Blocks receiving one done message per pending RSP task until gPendingRspTaskCount reaches zero, then
 * clears gCurrentViewChanged. Called from game_main_loop when the view changed, draining in-flight
 * frame tasks before the switch.
 */
void wait_for_pending_rsp_tasks(void) {
    s32 remainingCount;

    if (gPendingRspTaskCount != 0) {
        do {
            receive_message(&gRspTaskDoneQueue, 0, 1);
            remainingCount = gPendingRspTaskCount - 1;
            gPendingRspTaskCount = remainingCount;
        } while (remainingCount != 0);
    }
    gCurrentViewChanged = 0;
}

