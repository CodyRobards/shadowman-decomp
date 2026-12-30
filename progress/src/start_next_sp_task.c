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

M2C_UNK dequeue_next_sp_task(s32 *, s32 ***, s32 *);       /* extern */
M2C_UNK load_sp_task(s32 *);                       /* extern */
M2C_UNK osSpTaskStartGo(s32 *);                     /* extern */
M2C_UNK osWritebackDCacheAll();                     /* extern */
extern M2C_UNK gSpTaskState;

/**
 * Starts the next queued SP task if one is chosen. It sets freeSlotFlags bit 0 when gSpTaskState slot
 * 0 is empty and bit 1 when slot 1 is empty, then calls dequeue_next_sp_task (which also reports a
 * task taken from the queue through fromQueueTask). If a task was chosen it writes back the whole data
 * cache for a type-2 task, loads the task and its microcode into the SP with load_sp_task, starts it
 * with osSpTaskStartGo, records it in slot 0, and also records it in slot 1 when it came from the
 * queue. The M2C_FIELD accesses on gSpTaskState are kept because matching requires them.
 */
void start_next_sp_task(void) {
    s32 freeSlotFlags;
    s32 **chosenTaskPtr;
    s32 fromQueueTask;
    s32 slot0Free;

    chosenTaskPtr = NULL;
    fromQueueTask = 0;
    slot0Free = M2C_FIELD(&gSpTaskState, s32 ***, 0) == NULL;
    freeSlotFlags = slot0Free;
    if (M2C_FIELD(&gSpTaskState, s32 ***, 4) == NULL) {
        freeSlotFlags = slot0Free | 2;
    }
    dequeue_next_sp_task(&freeSlotFlags, &chosenTaskPtr, &fromQueueTask);
    if (chosenTaskPtr != NULL) {
        if (**chosenTaskPtr == 2) {
            osWritebackDCacheAll();
        }
        load_sp_task(*chosenTaskPtr);
        osSpTaskStartGo(*chosenTaskPtr);
        M2C_FIELD(&gSpTaskState, s32 ***, 0) = chosenTaskPtr;
        if (chosenTaskPtr == fromQueueTask) {
            M2C_FIELD(&gSpTaskState, s32 ***, 4) = chosenTaskPtr;
        }
    }
}

