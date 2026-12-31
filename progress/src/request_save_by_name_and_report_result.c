typedef struct { s32 unk0; s32 magic; s16 code; u8 data[4]; u8 name[0x12]; } PakSaveNameRequest;
typedef struct { s32 cmd; u8 unk4; u8 replyByte; u8 pad6[2]; s32 addr; s32 padC; void *resp; void *req; } PakSaveIoRequest;
typedef struct { u8 statusBytes[4]; s32 msg; } PakSaveReply;
void encode_pak_name(void *, void *);
void set_mem(void *, s32, s32);
u8 encode_pak_char(u8);
s32 send_message(void *, void *, s32);
s32 receive_message(void *, void *, s32);
s32 map_save_reply(s32);
void report_result(void *, s32);
void save_game_data(void *);
extern u8 gSaveMenuState[];
extern u8 gSineToggleQueue[];
extern u8 D_80046380[];
extern u8 D_002D6DB4[];
extern PakSaveIoRequest gSaveRequest;
extern s32 D_8007E03C;
extern s32 D_8007E050;
extern s32 D_8007E044;
extern s32 gSaveMenuItemTable;
extern u8 D_8007DC15;

/**
 * Send a type-5 Controller Pak request naming the save file: the Pak name is
 * encoded from D_002D6DB4 plus the slot character at gSaveMenuState+0x3EA,
 * then the reply is mapped with map_save_reply. Mapped codes 2, 3, 4/5 and 7
 * report the corresponding result (D_8007E03C/D_8007E050/D_8007E044/
 * gSaveMenuItemTable) on the save menu; any other code stores the reply's last
 * status byte in D_8007DC15 and proceeds to save_game_data.
 */
void request_save_by_name_and_report_result(void *saveMenu) {
    PakSaveNameRequest pakRequest;
    PakSaveReply pakReply;

    pakRequest.code = 0x3531;
    pakRequest.magic = 0x4E534445;
    encode_pak_name(D_002D6DB4, pakRequest.name);
    set_mem(pakRequest.data, 0, 4);
    pakRequest.data[0] = encode_pak_char(gSaveMenuState[0x3EA]);
    gSaveRequest.cmd = 5;
    gSaveRequest.req = &pakRequest;
    {
        u8 *replyBytes = pakReply.statusBytes;
        gSaveRequest.resp = replyBytes;
        gSaveRequest.addr = 0x4900;
        send_message(gSineToggleQueue, D_80046380, 1);
        receive_message(gSaveMenuState, &pakReply.msg, 1);
        gSaveRequest.replyByte = replyBytes[3];
    }
    switch (map_save_reply(pakReply.msg)) {
    case 2:
        report_result(saveMenu, D_8007E03C);
        break;
    case 3:
        report_result(saveMenu, D_8007E050);
        break;
    case 4:
        report_result(saveMenu, D_8007E044);
        break;
    case 5:
        report_result(saveMenu, D_8007E044);
        break;
    case 7:
        report_result(saveMenu, gSaveMenuItemTable);
        break;
    default:
        D_8007DC15 = pakReply.statusBytes[3];
        save_game_data(saveMenu);
        break;
    }
}
