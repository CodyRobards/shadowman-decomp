typedef struct OSThread_s {
    struct OSThread_s *next;
    s32 priority;
    struct OSThread_s **queue;
    struct OSThread_s *tlnext;
    u16 state;
    u16 flags;
} OSThread;
extern u32 __osDisableInt(void);
extern void __osRestoreInt(u32);
extern void func_80117FB8(OSThread **, OSThread *);
extern OSThread *dequeue_thread(OSThread **);
extern void func_80118020(void);
extern void enqueue_running_thread_and_switch(OSThread **, OSThread *);
extern OSThread *gRunningThread;
extern OSThread *D_800285D8;
void resume_thread(OSThread *t) {
    OSThread **ready;
    register u32 saveMask = __osDisableInt();
    switch (t->state) {
    case 8:
        t->state = 2;
        func_80117FB8(&D_800285D8, t);
        break;
    case 1:
        if (t->queue == NULL || t->queue == &D_800285D8) {
            t->state = 2;
            func_80117FB8(&D_800285D8, t);
        } else {
            t->state = 8;
            func_80117FB8(t->queue, t);
            func_80117FB8(&D_800285D8, dequeue_thread(t->queue));
        }
        break;
    }
    if (gRunningThread == NULL) {
        func_80118020();
    } else {
        ready = &D_800285D8;
        if (gRunningThread->priority < (*ready)->priority) {
            gRunningThread->state = 2;
            enqueue_running_thread_and_switch(ready, gRunningThread);
        }
    }
    __osRestoreInt(saveMask);
}
