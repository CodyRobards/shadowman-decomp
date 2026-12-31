/* identical to osViSetEvent in TWINE (local match library) (matched), with its names changed by decompdecomp */
/* identical to osViSetEvent in V-RALLY-PAL (local match library) (matched), with its names changed by decompdecomp */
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

s32 __osDisableInt(void);                                /* extern */
M2C_UNK __osRestoreInt(s32);                         /* extern */

/* The parts of the OS VI context this call touches: the retrace count at
 * +2 (a halfword inside the first word), and the message queue (+0x10)
 * and message (+0x14) the VI interrupt handler sends to on retrace. */
typedef struct {
    u16 pad00;
    s16 retraceCount;
    u8 pad04[0xC];
    void *mq;
    void *msg;
} OsViContext;

extern OsViContext *gOsViContext;

/**
 * Register the vertical-retrace event: with interrupts disabled, store
 * the message queue, the message to send it, and how many retraces pass
 * per message into the VI context, then restore interrupts. The VI
 * handler posts msg to mq every retraceCount retraces; the game's sole
 * caller (init_sp_task_queue_and_thread) hooks message 2 to the SP task
 * queue with a count of 1.
 */
void osViSetEvent(void *mq, void *msg, s16 retraceCount) {
    s32 savedIntState;

    savedIntState = __osDisableInt();
    gOsViContext->mq = mq;
    gOsViContext->msg = msg;
    gOsViContext->retraceCount = retraceCount;
    __osRestoreInt(savedIntState);
}
