/* adapted from similar verified C in osSendMesg in TWINE (matched), with its names changed by decompdecomp */
/* identical to send_message in V-RALLY-PAL (local match library) (matched), with its names changed by decompdecomp */
typedef void *OSMesg;
typedef struct OSThread_s OSThread;
struct OSThread_s { struct OSThread_s *next; s32 priority; struct OSThread_s **queue; struct OSThread_s *tlnext; u16 state; };
typedef struct OSMesgQueue_s {
    OSThread    *mtqueue;
    OSThread    *fullqueue;
    s32          validCount;
    s32          first;
    s32          msgCount;
    OSMesg      *msg;
} OSMesgQueue;

extern OSThread *gRunningThread;
extern u32 __osDisableInt(void);
extern void __osRestoreInt(u32);
extern void enqueue_running_thread_and_switch(OSThread **);
extern OSThread *dequeue_thread(OSThread **);
extern void resume_thread(OSThread *);

/* Sends msg to mq. If the queue is full, OS_MESG_BLOCK (flags == 1) puts
 * the running thread to sleep on the queue's fullqueue until there is
 * room; otherwise returns -1. Wakes a thread waiting to receive (queued
 * on mtqueue). Returns 0 on success. */
s32 send_message(OSMesgQueue *mq, OSMesg msg, s32 flags) {
    register u32 saveMask;
    register s32 last;

    saveMask = __osDisableInt();

    while (mq->validCount >= mq->msgCount) {
        if (flags == 1) {
            gRunningThread->state = (1 << 3);
            enqueue_running_thread_and_switch(&mq->fullqueue);
        } else {
            __osRestoreInt(saveMask);
            return -1;
        }
    }

    last = (mq->first + mq->validCount) % mq->msgCount;
    mq->msg[last] = msg;
    mq->validCount++;

    if (mq->mtqueue->next != 0) {
        resume_thread(dequeue_thread(&mq->mtqueue));
    }

    __osRestoreInt(saveMask);
    return 0;
}
