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

extern u8 gBackgroundTaskPending;
extern M2C_UNK gBackgroundTaskQueue;

/**
 * Returns 1 if the background thread is busy and 0 otherwise: either a task is pending
 * (gBackgroundTaskPending != 0) or the background task queue is full. The queue (BackgroundTaskQueue
 * at gBackgroundTaskQueue, as laid out in post_background_task) is full when its validCount word at +8
 * is >= its msgCount word at +0x10. Used by activate_model_entry to avoid queueing a model load while
 * a task is already in flight.
 */
s32 is_background_task_busy(void) {
    M2C_UNK *queue;
    if (gBackgroundTaskPending != 0) {
        return 1;
    }
    queue = &gBackgroundTaskQueue;
    return M2C_FIELD(queue, s32 *, 8) >= M2C_FIELD(queue, s32 *, 0x10);
}

