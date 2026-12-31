typedef struct T18230 {
    struct T18230 *next;
    s32 priority;
    struct T18230 **queue;
    struct T18230 *tlnext;
    u16 state;
} T18230;

s32 __osDisableInt(void);
void __osRestoreInt(s32);
void unlink_thread_from_queue(T18230 **, T18230 *);
void func_80118020(void);
extern T18230 *D_800285DC;
extern T18230 *gRunningThread;

void func_80118230(T18230 *t)
{
    s32 mask;
    T18230 *pred;

    mask = __osDisableInt();
    if (t == 0) {
        t = gRunningThread;
    } else if (t->state != 1) {
        unlink_thread_from_queue(t->queue, t);
    }
    pred = D_800285DC;
    if (pred == t) {
        D_800285DC = t->tlnext;
    } else {
        while (pred->priority != -1) {
            if (pred->tlnext == t) {
                pred->tlnext = t->tlnext;
                break;
            }
            pred = pred->tlnext;
        }
    }
    if (t == gRunningThread) {
        func_80118020();
    }
    __osRestoreInt(mask);
}
