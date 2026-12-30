s32 enqueue_running_thread_and_switch();
s32 func_80117FB8();
s32 func_80118330();
s32 func_80118350();
s32 unlink_thread_from_queue();
extern void *D_800285D8;
extern void *gRunningThread;

typedef struct OSThreadRec {
    struct OSThreadRec *next;
    s32 priority;
    void *queue;
    u8 pad0C[4];
    u16 state;
} OSThreadRec;

void func_80117044(void *t, s32 pri)
{
    void **__base_D_800285D8;
    s32 saved_mask;
    saved_mask = func_80118330();
    if (t == NULL)
    {
        t = gRunningThread;
    }
    if (((OSThreadRec *)t)->priority != pri)
    {
      s32 new_var;
        new_var = t != gRunningThread;
        ((OSThreadRec *)t)->priority = pri;
        if (new_var && (((OSThreadRec *)t)->state != 1))
        {
            unlink_thread_from_queue(((OSThreadRec *)t)->queue, pri, t);
            func_80117FB8(((OSThreadRec *)t)->queue, t);
        }
        do { do { do { do { __base_D_800285D8 = &D_800285D8; } while (0); } while (0); } while (0); } while (0);
        if (((OSThreadRec *)gRunningThread)->priority < ((OSThreadRec *)(*__base_D_800285D8))->priority)
        {
            ((OSThreadRec *)gRunningThread)->state = 2;
            /*__repair_pointer_balance*/if ((unsigned long)__base_D_800285D8 & 0x100) {
enqueue_running_thread_and_switch();
} else {
enqueue_running_thread_and_switch();
}
        }
    }
    func_80118350(saved_mask);
}
