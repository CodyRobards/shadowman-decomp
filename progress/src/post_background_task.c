void send_message(void *, void *, s32);
extern u8 gBackgroundTaskPending;
extern u8 gBackgroundTaskSlot;

/* One 16-byte message handed to the background thread: the task entry
 * point (stored as a word) plus its three arguments. Eight of these form
 * the ring at gBackgroundTaskMessages, indexed by gBackgroundTaskSlot. */
typedef struct BackgroundTaskMessage {
    s32 taskFunction;
    s32 arg1;
    s32 arg2;
    s32 arg3;
} BackgroundTaskMessage;

/* Message queue of the background thread (layout as in send_message):
 * validCount messages queued, msgCount slots in its buffer. */
typedef struct BackgroundTaskQueue {
    void *mtqueue;
    void *fullqueue;
    s32 validCount;
    s32 first;
    s32 msgCount;
    void *msg;
} BackgroundTaskQueue;

extern BackgroundTaskQueue gBackgroundTaskQueue;
extern BackgroundTaskMessage gBackgroundTaskMessages[8];

/**
 * Queue a task for the background thread. If the thread's message queue
 * still has a free slot, mark a task pending, fill the next message in
 * the 8-slot ring with the task function and its three arguments, post
 * that message to the queue, and advance the ring index. Does nothing
 * when the queue is full.
 */
void post_background_task(s32 taskFunction, s32 taskArg1, s32 taskArg2, s32 taskArg3) {
    BackgroundTaskMessage *messageBase;
    BackgroundTaskMessage *task;
    BackgroundTaskQueue *queue;

    queue = &gBackgroundTaskQueue;
    if (queue->validCount < queue->msgCount) {
        gBackgroundTaskPending = 1;
        do { messageBase = gBackgroundTaskMessages;
 task = messageBase + gBackgroundTaskSlot;
        task->arg2 = taskArg2;
        task->taskFunction = taskFunction;
        task->arg1 = taskArg1;
        task->arg3 = taskArg3;
        send_message(queue, task, 0); } while (0);
        gBackgroundTaskSlot = (gBackgroundTaskSlot + 1) & 7;
    }
}
