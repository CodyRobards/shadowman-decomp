extern s32 receiveMessage(s32, s32 *, s32);
extern s32 sendMessage(s32 *, s32 *, s32);
extern s32 D_8002D1A8[];
extern s32 gSineToggleQueue;

s32 receive_reply_is_zero(s32 arg0) {
    s32 sp10;
    s32 *p;

    p = D_8002D1A8;
    p[1] = arg0;
    sendMessage(&gSineToggleQueue, D_8002D1A8, 1);
    receiveMessage(arg0, &sp10, 1);
    p[1] = 0;
    return sp10 == 0;
}

