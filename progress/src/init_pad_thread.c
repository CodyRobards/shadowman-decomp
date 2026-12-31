void set_mem(void *, u32, u32);
void osCreateMesgQueue(void *, void *, s32);
void create_thread(void *, s32, s32, s32);
void send_message(void *, void *, s32);
extern u8 D_222258[];
extern u8 gPadThreadMessages[];
extern u8 gPadState[];

/**
 * Starts the pad input thread (entry point at ROM 0x222258). The two
 * init messages in gPadThreadMessages (type 1 at +0, type 2 at +0xC)
 * are prepared, gPadState is cleared, its message queue is created at
 * gPadState+0x114 with its buffer at +0x12C (0x14 entries), the thread
 * is created and resumed, both init messages are sent to the queue,
 * and the running flag byte at gPadState+0x17D is set.
 */
void init_pad_thread(void) {
    u8 *padMsgQueue;
    u8 *initMessages;

    initMessages = gPadThreadMessages;
    set_mem(initMessages, 0, 0x18);
    *(s32 *)(initMessages + 0) = 1;
    *(s32 *)(initMessages + 0xC) = 2;
    set_mem(gPadState, 0, 0x1C8);
    padMsgQueue = gPadState + 0x114;
    osCreateMesgQueue(padMsgQueue, gPadState + 0x12C, 0x14);
    create_thread(D_222258, 0x100, 0x78, 8);
    send_message(padMsgQueue, initMessages, 1);
    send_message(padMsgQueue, initMessages + 0xC, 1);
    *(s8 *)(gPadState + 0x17D) = 1;
}
