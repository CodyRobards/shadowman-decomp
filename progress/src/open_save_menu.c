typedef struct { s32 unk0; s32 currentMenuId; u8 *data; } MenuDriver2BC;
typedef struct { s32 buf3E8a; s32 buf3E8b; u8 pad8[8]; s32 buf488; s32 buf4B0; s32 buf528; } PakBuffers2BC;
typedef struct { s32 type; s8 slotIndex; } PakRequest2BC;
typedef struct { u8 pad0[0x3E8]; u8 shadowmanSaveCount; u8 pad3E9[0xD]; u16 emptySlotCount; u8 pad3F8[8]; u32 pakSizeResult; } SaveScanState2BC;
typedef struct { s32 stack[13]; u16 count; } MenuStack2BC;
extern MenuDriver2BC *D_8007DB68;
extern PakBuffers2BC gSaveMenuItemTable;
extern PakRequest2BC gSaveRequest;
extern u8 D_80046380[];
extern s8 gSavePakScanViaQueue;
extern u8 gSineToggleQueue[];
extern s8 gSaveMenuActive;
extern SaveScanState2BC gSaveMenuState;
s32 send_message(void *, void *, s32);
s32 receive_message(void *, void *, s32);
s32 map_save_reply(s32);
void begin_save_pak_scan(s32);
s32 step_save_pak_scan(void);
void open_menu_screen(u8 *);

/**
 * Opens the save menu. Points the Pak buffers at the driver data area,
 * sends the initial Pak request (type 0) and maps the reply: error replies
 * open the +0x3E8/+0x460 menu screens (remembering the current menu id on
 * the caller's stack) and return. Otherwise it runs the Pak slot scan to
 * completion with step_save_pak_scan, mapping the final reply the same way.
 * If the Pak has no empty slot (or is smaller than 0x4900 pages) and holds
 * no Shadowman saves, the +0x410 screen is opened instead; otherwise the
 * save menu becomes active.
 */
void open_save_menu(MenuStack2BC *menuStack) {
    s32 replyMsg;
    s32 mappedReply;

    gSaveMenuItemTable.buf3E8a = gSaveMenuItemTable.buf3E8b = (s32)(D_8007DB68->data + 0x3E8);
    gSaveMenuItemTable.buf528 = (s32)(D_8007DB68->data + 0x528);
    gSaveMenuItemTable.buf488 = (s32)(D_8007DB68->data + 0x488);
    gSaveMenuItemTable.buf4B0 = (s32)(D_8007DB68->data + 0x4B0);
    gSaveRequest.type = 0;
    gSaveRequest.slotIndex = 0;
    send_message(gSineToggleQueue, D_80046380, 1);
    receive_message(&gSaveMenuState, &replyMsg, 1);
    mappedReply = map_save_reply(replyMsg);
    gSavePakScanViaQueue = 0;
#define PUSH_MENU(off) open_menu_screen(D_8007DB68->data + off); menuStack->stack[(s16)menuStack->count++] = D_8007DB68->currentMenuId; return
    switch (mappedReply) {
    case 2:
    case 4:
    case 6:
    case 7:
        PUSH_MENU(0x3E8);
    case 5:
        PUSH_MENU(0x460);
    case 3:
        break;
    }
    begin_save_pak_scan(0);
    gSaveMenuActive = 0;
    do {
        mappedReply = step_save_pak_scan();
    } while (mappedReply == 1);
    switch (mappedReply) {
    case 2:
    case 4:
    case 6:
    case 7:
        PUSH_MENU(0x3E8);
    case 5:
        PUSH_MENU(0x460);
    case 3:
        break;
    }
    if (gSaveMenuState.emptySlotCount == 0 || gSaveMenuState.pakSizeResult < 0x4900) {
        if (gSaveMenuState.shadowmanSaveCount == 0) {
            open_menu_screen(D_8007DB68->data + 0x410);
            menuStack->stack[(s16)menuStack->count++] = D_8007DB68->currentMenuId;
        }
    }
    gSaveMenuActive = 1;
}
