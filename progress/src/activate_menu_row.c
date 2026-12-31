typedef s32 M2C_UNK;
s32 report_result(void *, s32);
s32 get_selected_index(void *);
s32 get_menu_item(void *, u8);
void request_load_and_report_result(void *);
void request_save_by_name_and_report_result(void *);
extern s32 gSaveRequest;
extern s8 D_8007DC15;
extern u8 gSaveMenuState[];
extern s32 D_8007E054;
extern s32 D_8007E05C;

/**
 * Handles confirming the selected save-menu row: rowIndex is the selected index adjusted by the menu
 * scroll state in gSaveMenuState. Depending on mode (state+0x3E4: 0/1/2) and the row entry's flag
 * bytes (0x5A/0x5B), it stores the chosen item into the menu list, then either queues a save request
 * (mode 0, report_result with D_8007E054), calls request_load_and_report_result (mode 1), request_save_by_name_and_report_result (mode 2 first
 * branch), or report_result with D_8007E05C (mode 2 second branch), setting the pending row D_8007DC15
 * where required, and sets the mode to 3 (done) in all action cases.
 */
void activate_menu_row(void *menu) {
    s32 rowIndex;
    s32 entryOffset;

    rowIndex = (get_selected_index(*(void **)((s8 *)menu + 0x28)) - gSaveMenuState[0x3ED]) + gSaveMenuState[0x3EC];
    switch ((u32)*(s32 *)(gSaveMenuState + 0x3E4)) {
    case 0:
        entryOffset = rowIndex * 0x3C;
        if (gSaveMenuState[entryOffset + 0x5A] == 0) {
            *(s32 *)((s8 *)*(void **)((s8 *)menu + 0x28) + 8) = get_menu_item(*(void **)((s8 *)menu + 0x28), gSaveMenuState[0x3F0]);
            *(s32 *)((s8 *)&gSaveRequest + 0) = 4;
            *(s32 *)((s8 *)&gSaveRequest + 0x14) = (s32)(gSaveMenuState + entryOffset + 0x38);
            report_result(menu, D_8007E054);
            *(s32 *)(gSaveMenuState + 0x3E4) = 3;
        }
        return;
    case 1:
        if (gSaveMenuState[rowIndex * 0x3C + 0x5B] != 0) {
            *(s32 *)((s8 *)*(void **)((s8 *)menu + 0x28) + 8) = get_menu_item(*(void **)((s8 *)menu + 0x28), gSaveMenuState[0x3F0]);
            D_8007DC15 = rowIndex;
            request_load_and_report_result(menu);
            *(s32 *)(gSaveMenuState + 0x3E4) = 3;
        }
        return;
    case 2:
        if (gSaveMenuState[rowIndex * 0x3C + 0x5A] != 0 && gSaveMenuState[0x3E9] == 0) {
            *(s32 *)((s8 *)*(void **)((s8 *)menu + 0x28) + 8) = get_menu_item(*(void **)((s8 *)menu + 0x28), gSaveMenuState[0x3F0]);
            request_save_by_name_and_report_result(menu);
            *(s32 *)(gSaveMenuState + 0x3E4) = 3;
            return;
        }
        if (gSaveMenuState[rowIndex * 0x3C + 0x5B] != 0) {
            *(s32 *)((s8 *)*(void **)((s8 *)menu + 0x28) + 8) = get_menu_item(*(void **)((s8 *)menu + 0x28), gSaveMenuState[0x3F0]);
            D_8007DC15 = rowIndex;
            report_result(menu, D_8007E05C);
            *(s32 *)(gSaveMenuState + 0x3E4) = 3;
        }
        return;
    }
}

