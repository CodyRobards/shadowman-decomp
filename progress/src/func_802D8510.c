extern s32 D_8005901C, D_80046380, D_8007DC30, D_8007E03C, D_8007E050, D_8007E058, D_8007E074;
s32 receiveMessage(void *, s32 *, s32);
s32 sendMessage(void *, void *, s32);
s32 reportResult(s32, s32);
u32 mapSaveReply(s32);

void func_802D8510(s32 arg0) {
    s32 sp10;
    s32 v;

    sendMessage(&D_8005901C, &D_80046380, 1);
    receiveMessage(&D_8007DC30, &sp10, 1);
    switch (mapSaveReply(sp10)) {
    case 2:
        v = D_8007E03C;
        break;
    case 3:
        v = D_8007E050;
        break;
    case 4:
    case 6:
        v = D_8007E058;
        break;
    default:
        v = D_8007E074;
        break;
    }
    reportResult(arg0, v);
}

