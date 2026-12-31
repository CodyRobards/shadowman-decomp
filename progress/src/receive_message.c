/* adapted from similar verified C in osRecvMesg in TWINE (matched), with its names changed by decompdecomp */
/* identical to receive_message in V-RALLY-PAL (local match library) (matched), with its names changed by decompdecomp */
typedef void *OSMesg;
typedef s32 OSPri;

typedef struct OSThread_s {
    struct OSThread_s *next;
    OSPri priority;
    struct OSThread_s **queue;
    struct OSThread_s *tlnext;
    u16 state;
} OSThread;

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

/* Receives the next message from a queue. If the queue is empty, flag 0 returns -1 at once; otherwise the thread blocks until a message arrives. Copies the message to *msg if msg is non-null, then wakes the first blocked sender. */
/**
 * N64 OS message-queue receive: disables interrupts, copies the next queued message to *msg if
 * requested, and wakes a blocked sender; with flag 0 it returns -1 at once when the queue is empty
 * instead of blocking the running thread.
 */
s32 receive_message(OSMesgQueue *msgQueue, OSMesg *msg, s32 flags) {
    register u32 saveMask;

    saveMask = __osDisableInt();

    while ((((msgQueue)->validCount) == 0)) {
        if (flags == 0) {
            do { __osRestoreInt(saveMask); } while (0);
            return -1;
        } else {
            gRunningThread->state = (1 << 3);
            enqueue_running_thread_and_switch(&msgQueue->mtqueue);
        }
    }

    if (msg != 0) {
        *msg = msgQueue->msg[msgQueue->first];
    }

    msgQueue->first = (msgQueue->first + 1) % msgQueue->msgCount;
    msgQueue->validCount--;

    if (msgQueue->fullqueue->next != 0) {
        resume_thread(dequeue_thread(&msgQueue->fullqueue));
    }

    __osRestoreInt(saveMask);
    return 0;
}

