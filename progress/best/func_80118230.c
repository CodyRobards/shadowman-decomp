typedef struct T { struct T *next; s32 priority; struct T **queue; struct T *tlnext; u16 state; } T;
s32 __osDisableInt();
void __osRestoreInt(s32);
void unlink_thread_from_queue(T **, T *);
void func_80118020(void);
extern T *D_800285DC;
extern T *gRunningThread;

void func_80118230(T *t) {
    s32 mask = __osDisableInt();
    T *pred;
    T **head;
    if (t == 0) {
        t = gRunningThread;
        goto check;
    } else if (t->state != 1) {
        unlink_thread_from_queue(t->queue, t);
    }
    head = (T **)(s32)0x800285DC;
    if (*head == t) {
        *head = t->tlnext;
    } else {
        pred = *head;
        while (pred->priority != -1) {
            if (pred->tlnext == t) {
                pred->tlnext = t->tlnext;
                break;
            }
            pred = pred->tlnext;
        }
    }
check:
    if (t == gRunningThread) {
        func_80118020();
    }
    __osRestoreInt(mask);
}
