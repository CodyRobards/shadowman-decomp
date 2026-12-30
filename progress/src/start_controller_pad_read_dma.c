extern void func_8011412C(void);
extern void init_si_queue_and_wait(void);
extern void releasePadReadLock(void);
extern s32 __osSiRawStartDma(s32, void *);
extern void receiveMessage(s32, s32, s32);
extern s32 D_8004EDF0;
extern u8 gPifCommandType;

s32 start_controller_pad_read_dma(s32 arg0) {
    s32 temp_v0;
    u8 *flag;

    init_si_queue_and_wait();
    flag = &gPifCommandType;
    if (*flag != 1) {
        func_8011412C();
        __osSiRawStartDma(1, &D_8004EDF0);
        receiveMessage(arg0, 0, 1);
    }
    temp_v0 = __osSiRawStartDma(0, &D_8004EDF0);
    *flag = 1;
    releasePadReadLock();
    return temp_v0;
}
