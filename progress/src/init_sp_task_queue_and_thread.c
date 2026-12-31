extern u8 D_1060D0[];
extern s32 D_800285C4;
extern s32 gFrameTickCount;
extern s32 gSpTaskState;
extern s32 D_8004AF34;
void osCreateMesgQueue(void *, void *, s32);
void osViSetEvent(void *, s32, s32);
void set_os_event_message(s32, void *, s32);
s32 create_thread(void *, s32, s32, s32);

/**
 * Boot-time SP task setup (called during startup after VI mode is set): clears gFrameTickCount and the
 * first five words of gSpTaskState (the SP slot/task pointers at +0..+0x10), creates the message queue
 * at gSpTaskState+0x14 with its 0x14-entry buffer at +0x2C, registers event messages 4/9/0xE on it,
 * hooks VI retrace with osViSetEvent(queue, 2, 1), spins forever if the error word D_800285C4 is
 * nonzero, and finally creates the SP thread (entry at 0x1060D0, priority 0x7E, id 4), storing its
 * handle in D_8004AF34.
 */
void init_sp_task_queue_and_thread(void) {
    s8 *spTaskState;
    void *messageQueue;
    spTaskState = (s8 *)&gSpTaskState;
    messageQueue = spTaskState + 0x14;
    gFrameTickCount = 0;
    *(s32 *)(spTaskState + 0xC) = 0;
    *(s32 *)(spTaskState + 0x8) = 0;
    *(s32 *)(spTaskState + 0x0) = 0;
    *(s32 *)(spTaskState + 0x4) = 0;
    *(s32 *)(spTaskState + 0x10) = 0;
    osCreateMesgQueue(messageQueue, spTaskState + 0x2C, 0x14);
    set_os_event_message(4, messageQueue, 1);
    set_os_event_message(9, messageQueue, 0);
    set_os_event_message(0xE, messageQueue, 3);
    osViSetEvent(messageQueue, 2, 1);
    if (D_800285C4 != 0) {
        while (1) {}
    }
    D_8004AF34 = create_thread(D_1060D0, 0x200, 0x7E, 4);
}
