typedef struct { s32 unk_00; u8 unk_04; } S802D9658;
void sendMessage(void *, void *, s32);
void receiveMessage(void *, s32 *, s32);
void reportResult(void *, s32);
u32 mapSaveReply(s32);
extern u8 D_80046380[];
extern u8 D_8004638C;
extern u8 D_8005901C[];
extern S802D9658 gSaveRequest;
extern u8 gSaveMenuState[];
extern s32 D_8007E038;
extern s32 D_8007E03C;
extern s32 D_8007E048;
extern s32 D_8007E04C;
extern s32 D_8007E050;
extern void *jtbl_2D6DD8[];

void func_802D9658(void *arg0) {
    static void *cases[] = { &&inner_a, &&inner_b, &&inner_c, &&inner_d, &&end };
    s32 sp10;
    u32 res;

    gSaveRequest.unk_00 = 0;
    gSaveRequest.unk_04 = 0;
    sendMessage(D_8005901C, D_80046380, 1);
    receiveMessage(gSaveMenuState, &sp10, 1);
    res = mapSaveReply(sp10);
    switch (res) {
    case 0:
    case 3:
        reportResult(arg0, D_8007E050);
        break;
    case 2:
        reportResult(arg0, D_8007E03C);
        break;
    case 7:
        reportResult(arg0, D_8007E038);
        break;
    default:
        gSaveRequest.unk_00 = 3;
        sendMessage(D_8005901C, D_80046380, 1);
        receiveMessage(gSaveMenuState, &sp10, 1);
        res = mapSaveReply(sp10);
        D_8004638C = 1;
        if (res == 0) {
            reportResult(arg0, D_8007E048);
            break;
        }
        if (res - 2 >= 6) {
            goto end;
        }
        goto *jtbl_2D6DD8[res - 2];
    inner_a:
        reportResult(arg0, D_8007E050);
        break;
    inner_b:
        reportResult(arg0, D_8007E03C);
        break;
    inner_c:
        reportResult(arg0, D_8007E04C);
        break;
    inner_d:
        reportResult(arg0, D_8007E038);
        break;
    }
end:
    ;
}
