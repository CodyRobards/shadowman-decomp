typedef struct { s32 unk_00; u8 unk_04; } S802D9658;
void send_message(void *, void *, s32);
void receive_message(void *, s32 *, s32);
void report_result(void *, s32);
u32 map_save_reply(s32);
extern u8 D_80046380[];
extern u8 gSavePakScanViaQueue;
extern u8 gSineToggleQueue[];
extern S802D9658 gSaveRequest;
extern u8 gSaveMenuState[];
extern s32 gSaveMenuItemTable;
extern s32 D_8007E03C;
extern s32 D_8007E048;
extern s32 D_8007E04C;
extern s32 D_8007E050;
extern void *jtbl_2D6DD8[];

/**
 * Send a type-0 save request through the message queue, receive the reply on the save-menu queue and
 * map its status with map_save_reply. Result codes 0/3, 2 and 7 report their result codes (D_8007E050,
 * D_8007E03C, gSaveMenuItemTable) on the save menu state. Any other code retries once with a type-3 request
 * (also setting the retry flag gSavePakScanViaQueue); the second reply reports D_8007E048 for code 0,
 * D_8007E050/D_8007E03C/D_8007E04C/gSaveMenuItemTable for codes 2-5 (via the ROM jump table), and nothing for
 * code 6 or out-of-range codes.
 */
void request_save_and_report_result(void *saveMenu) {
    static void *cases[] = { &&inner_a, &&inner_b, &&inner_c, &&inner_d, &&end };
    s32 replyStatus;
    u32 resultCode;

    gSaveRequest.unk_00 = 0;
    gSaveRequest.unk_04 = 0;
    send_message(gSineToggleQueue, D_80046380, 1);
    receive_message(gSaveMenuState, &replyStatus, 1);
    resultCode = map_save_reply(replyStatus);
    switch (resultCode) {
    case 0:
    case 3:
        report_result(saveMenu, D_8007E050);
        break;
    case 2:
        report_result(saveMenu, D_8007E03C);
        break;
    case 7:
        report_result(saveMenu, gSaveMenuItemTable);
        break;
    default:
        gSaveRequest.unk_00 = 3;
        send_message(gSineToggleQueue, D_80046380, 1);
        receive_message(gSaveMenuState, &replyStatus, 1);
        resultCode = map_save_reply(replyStatus);
        gSavePakScanViaQueue = 1;
        if (resultCode == 0) {
            report_result(saveMenu, D_8007E048);
            break;
        }
        if (resultCode - 2 >= 6) {
            goto end;
        }
        goto *jtbl_2D6DD8[resultCode - 2];
    inner_a:
        report_result(saveMenu, D_8007E050);
        break;
    inner_b:
        report_result(saveMenu, D_8007E03C);
        break;
    inner_c:
        report_result(saveMenu, D_8007E04C);
        break;
    inner_d:
        report_result(saveMenu, gSaveMenuItemTable);
        break;
    }
end:
    ;
}
