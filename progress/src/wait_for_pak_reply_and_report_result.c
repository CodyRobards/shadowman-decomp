extern s32 gSineToggleQueue, D_80046380, gSaveMenuState, D_8007E03C, D_8007E050, D_8007E058, gSaveMenuList;
s32 receiveMessage(void *, s32 *, s32);
s32 sendMessage(void *, void *, s32);
s32 report_result(s32, s32);
u32 mapSaveReply(s32);

/**
 * Sends the pre-queued message at D_80046380 on the Controller Pak queue, waits for the reply on the
 * save-menu queue and maps it with mapSaveReply: codes 2, 3 and 4/6 report the failure results
 * D_8007E03C, D_8007E050 and D_8007E058, any other code reports gSaveMenuList, via report_result on the
 * save menu.
 */
void wait_for_pak_reply_and_report_result(s32 saveMenu) {
    s32 replyStatus;
    s32 result;

    sendMessage(&gSineToggleQueue, &D_80046380, 1);
    receiveMessage(&gSaveMenuState, &replyStatus, 1);
    switch (mapSaveReply(replyStatus)) {
    case 2:
        result = D_8007E03C;
        break;
    case 3:
        result = D_8007E050;
        break;
    case 4:
    case 6:
        result = D_8007E058;
        break;
    default:
        result = gSaveMenuList;
        break;
    }
    report_result(saveMenu, result);
}

