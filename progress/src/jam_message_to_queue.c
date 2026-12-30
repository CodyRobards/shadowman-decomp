typedef void *OSMesg;
typedef s32 OSPri;

/* Libultra-style thread node. `queue` points at the queue head pointer the
 * thread is waiting on, and `state` is its scheduler state. */
typedef struct OSThread_s {
    struct OSThread_s *next;
    OSPri priority;
    struct OSThread_s **queue;
    struct OSThread_s *tlnext;
    u16 state;
} OSThread;

/* Message queue: `mtqueue` holds receivers waiting for a message,
 * `fullqueue` senders waiting for space, `validCount` messages are
 * currently queued in the `msgCount`-slot ring buffer `msg`, whose next
 * write goes at `first`. */
typedef struct OSMesgQueue_s {
    OSThread *mtqueue;
    OSThread *fullqueue;
    s32 validCount;
    s32 first;
    s32 msgCount;
    OSMesg *msg;
} OSMesgQueue;

extern OSThread *gRunningThread;
extern u32 __osDisableInt(void);
extern void __osRestoreInt(u32);
extern void enqueue_running_thread_and_switch(OSThread **);
extern OSThread *dequeue_thread(OSThread **);
extern void resume_thread(OSThread *);

/**
 * Sends a message to the front of a queue, jamming it in ahead of others:
 * with interrupts off, if the queue is full the running thread is marked
 * blocked and switched away onto the full queue when flag is 1, otherwise
 * -1 is returned. The message goes in at the slot before the current head
 * of the ring, and if a receiver is waiting it is dequeued and resumed.
 */
s32 jam_message_to_queue(OSMesgQueue *mq, OSMesg msg, s32 flag) {
    register u32 saveMask;

    saveMask = __osDisableInt();

    while (mq->validCount >= mq->msgCount) {
        if (flag == 1) {
            gRunningThread->state = (1 << 3);
            enqueue_running_thread_and_switch(&mq->fullqueue);
        } else {
            __osRestoreInt(saveMask);
            return -1;
        }
    }

    mq->first = (mq->first + mq->msgCount - 1) % mq->msgCount;
    mq->msg[mq->first] = msg;
    mq->validCount++;

    if (mq->mtqueue->next != 0) {
        resume_thread(dequeue_thread(&mq->mtqueue));
    }

    __osRestoreInt(saveMask);
    return 0;
}
