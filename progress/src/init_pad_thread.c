void setMem(void *, u32, u32);
void osCreateMesgQueue(void *, void *, s32);
void create_thread(void *, s32, s32, s32);
void sendMessage(void *, void *, s32);
extern u8 D_222258[];
extern u8 gPadThreadMessages[];
extern u8 gPadState[];

void init_pad_thread(void) {
    u8 *s0;
    u8 *s2;

    s2 = gPadThreadMessages;
    setMem(s2, 0, 0x18);
    *(s32 *)(s2 + 0) = 1;
    *(s32 *)(s2 + 0xC) = 2;
    setMem(gPadState, 0, 0x1C8);
    s0 = gPadState + 0x114;
    osCreateMesgQueue(s0, gPadState + 0x12C, 0x14);
    create_thread(D_222258, 0x100, 0x78, 8);
    sendMessage(s0, s2, 1);
    sendMessage(s0, s2 + 0xC, 1);
    *(s8 *)(gPadState + 0x17D) = 1;
}

