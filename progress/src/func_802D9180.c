typedef s32 M2C_UNK;
M2C_UNK receiveMessage(M2C_UNK *, s32 *, M2C_UNK);
M2C_UNK sendMessage(M2C_UNK *, M2C_UNK *, M2C_UNK, M2C_UNK);
s32 allocBuffer(M2C_UNK);
M2C_UNK reportResult(s32, s32);
M2C_UNK loadGameData(s32, s32);
u32 mapSaveReply(s32);
extern M2C_UNK D_80046380;
extern M2C_UNK D_8005901C;
extern M2C_UNK gSaveRequest;
extern M2C_UNK gSaveMenuState;
extern s32 D_8007E03C;
extern s32 D_8007E050;
extern s32 D_8007E06C;

void func_802D9180(s32 arg0) {
    s32 sp10;
    s32 temp_v0;
    u32 r;

    temp_v0 = allocBuffer(0x4900);
    *(s32 *)((s8 *)&gSaveRequest + 0) = 6;
    *(s16 *)((s8 *)&gSaveRequest + 6) = 0;
    *(s32 *)((s8 *)&gSaveRequest + 0xC) = 0;
    *(s32 *)((s8 *)&gSaveRequest + 8) = 0x4900;
    *(s32 *)((s8 *)&gSaveRequest + 0x14) = temp_v0;
    sendMessage(&D_8005901C, &D_80046380, 1, 0x4900);
    receiveMessage(&gSaveMenuState, &sp10, 1);
    r = mapSaveReply(sp10);
    switch (r) {
        case 2:
            reportResult(arg0, D_8007E03C);
            return;
        case 3:
            reportResult(arg0, D_8007E050);
            return;
        case 4:
            reportResult(arg0, D_8007E06C);
            return;
        default:
            loadGameData(arg0, temp_v0);
            return;
    }
}

