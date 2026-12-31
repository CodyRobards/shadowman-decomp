typedef s32 M2C_UNK;
M2C_UNK receive_message(M2C_UNK *, s32 *, M2C_UNK);
M2C_UNK send_message(M2C_UNK *, M2C_UNK *, M2C_UNK, M2C_UNK);
s32 alloc_buffer(M2C_UNK);
M2C_UNK report_result(s32, s32);
M2C_UNK load_game_data(s32, s32);
u32 map_save_reply(s32);
extern M2C_UNK D_80046380;
extern M2C_UNK gSineToggleQueue;
extern M2C_UNK gSaveRequest;
extern M2C_UNK gSaveMenuState;
extern s32 D_8007E03C;
extern s32 D_8007E050;
extern s32 D_8007E06C;

/**
 * Load a saved game from the Controller Pak: allocates a 0x4900-byte buffer, queues a type-6 request
 * in gSaveRequest (addr 0x4900, request buffer) on the Pak message queue and waits for the reply on
 * the save-menu queue. Mapped reply codes 2, 3 and 4 report the corresponding failure result on the
 * save menu; any other code hands the buffer to load_game_data, which validates and applies it.
 */
void request_load_and_report_result(s32 saveMenu) {
    s32 replyStatus;
    s32 saveBuffer;
    u32 resultCode;

    saveBuffer = alloc_buffer(0x4900);
    *(s32 *)((s8 *)&gSaveRequest + 0) = 6;
    *(s16 *)((s8 *)&gSaveRequest + 6) = 0;
    *(s32 *)((s8 *)&gSaveRequest + 0xC) = 0;
    *(s32 *)((s8 *)&gSaveRequest + 8) = 0x4900;
    *(s32 *)((s8 *)&gSaveRequest + 0x14) = saveBuffer;
    send_message(&gSineToggleQueue, &D_80046380, 1, 0x4900);
    receive_message(&gSaveMenuState, &replyStatus, 1);
    resultCode = map_save_reply(replyStatus);
    switch (resultCode) {
        case 2:
            report_result(saveMenu, D_8007E03C);
            return;
        case 3:
            report_result(saveMenu, D_8007E050);
            return;
        case 4:
            report_result(saveMenu, D_8007E06C);
            return;
        default:
            load_game_data(saveMenu, saveBuffer);
            return;
    }
}

