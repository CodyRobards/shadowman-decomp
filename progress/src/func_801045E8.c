extern s32 receiveMessage(s32, s32, s32);
extern s32 sendMessage(void *, s32 *, s32, s32);
extern s32 gEntryUnpackRequestQueue;

void func_801045E8(s32 arg0, s16 arg1, s32 arg2, s32 arg3, u8 arg4) {
    s32 sp10[6];
    sp10[0] = arg0;
    sp10[1] = arg2;
    sp10[3] = (s32) arg1;
    sp10[5] = arg3;
    sendMessage(&gEntryUnpackRequestQueue, sp10, 1, arg3);
    if (arg4) {
        receiveMessage(arg3, 0, 1);
    }
}
