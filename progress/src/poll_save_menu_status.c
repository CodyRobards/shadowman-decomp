extern u8 gSaveMenuActive, D_80059088, gSavePakScanViaQueue;
extern s32 D_8007E03C, D_8007E044, D_8007E050;
extern struct { s32 first, second, enabled, special; } gSaveMenuItemTable;
s32 step_save_pak_scan(void);
void begin_save_pak_scan(s8);
void report_result(void *, s32);
/**
 * Polls the Controller Pak save-scan on behalf of the save menu. While the menu is already active it
 * reports the pending result code (D_8007E03C) unless D_80059088 is 1; otherwise it steps the scan one
 * frame, marks the menu active when the scan completes, restarts the scan on status 6, and reports the
 * per-status result code stored at gSaveMenuItemTable/D_8007E03C/D_8007E044/D_8007E050 for statuses 2-5 and 7.
 */
void poll_save_menu_status(void *owner) {
    s32 scanStatus;
    if (gSaveMenuActive) {
        if (D_80059088 != 1) report_result(owner, D_8007E03C);
        return;
    }
    scanStatus = step_save_pak_scan();
    if (scanStatus == 0) {
        gSaveMenuActive = 1;
        return;
    }
    switch (scanStatus - 2) {
    case 4: gSavePakScanViaQueue = 1; begin_save_pak_scan(0); return;
    case 0: if (D_8007E03C) report_result(owner, D_8007E03C); return;
    case 1: if (D_8007E050) report_result(owner, D_8007E050); return;
    case 2: if (gSaveMenuItemTable.enabled) report_result(owner, gSaveMenuItemTable.special); return;
    case 3: if (D_8007E044) report_result(owner, D_8007E044); return;
    case 5: if (gSaveMenuItemTable.first) report_result(owner, gSaveMenuItemTable.first); return;
    }
}

