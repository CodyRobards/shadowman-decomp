s32 __osDisableInt(void);
void unlink_thread_from_queue(s32, void *);
void enqueue_running_thread_and_switch(s32);
int __osRestoreInt(s32);
extern void *gRunningThread;
void func_801172C0(void *arg0) {
    s32 saved;
    u16 v;
    saved = __osDisableInt();
    v = arg0 ? *(u16 *)((u8 *)arg0 + 0x10) : 4;
    switch (v) {
        case 4:
            *(s16 *)((u8 *)gRunningThread + 0x10) = 1;
            enqueue_running_thread_and_switch(0);
            break;
        case 2:
        case 8:
            *(u16 *)((u8 *)arg0 + 0x10) = 1;
            unlink_thread_from_queue(*(s32 *)((u8 *)arg0 + 8), arg0);
            break;
    }
    __osRestoreInt(saved);
}
