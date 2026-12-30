s32 __osDisableInt(void);
void unlink_thread_from_queue(s32, void *);
void enqueue_running_thread_and_switch(s32);
int __osRestoreInt(s32);
extern void *gRunningThread;
/**
 * Stops an OS thread with interrupts disabled (NULL means the running thread). If the thread is
 * running (state field at +0x10 equals 4), the running thread is marked stopped (state 1) and enqueued
 * for a context switch via enqueue_running_thread_and_switch. If it is runnable (2) or waiting (8), it
 * is marked stopped and unlinked from the queue whose pointer is stored at +0x8. Interrupts are
 * restored before returning. Called by pump_background_thread to pause its background thread between
 * priority changes.
 */
void stop_thread(void *thread) {
    s32 savedMask;
    u16 state;
    savedMask = __osDisableInt();
    state = thread ? *(u16 *)((u8 *)thread + 0x10) : 4;
    switch (state) {
        case 4:
            *(s16 *)((u8 *)gRunningThread + 0x10) = 1;
            enqueue_running_thread_and_switch(0);
            break;
        case 2:
        case 8:
            *(u16 *)((u8 *)thread + 0x10) = 1;
            unlink_thread_from_queue(*(s32 *)((u8 *)thread + 8), thread);
            break;
    }
    __osRestoreInt(savedMask);
}
