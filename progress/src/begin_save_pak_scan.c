s32 send_message(void *, void *, s32);
extern u8 gSavePakScanViaQueue;
extern u8 gSineToggleQueue[];
extern u8 D_80046380[];
extern u8 gSaveRequest[];
extern u8 gSaveMenuState[];

/**
 * Starts a Pak slot scan for the save menu: writes a type-0 Pak request for slotIndex, posts the
 * scan message to the Pak queue (via D_80046380 when gSavePakScanViaQueue is set, otherwise directly to the
 * save-menu state queue with a NULL message), clears gSavePakScanViaQueue, and zeroes the scan-state fields
 * at gSaveMenuState+0x3E0..0x3FC (save count, empty-slot count and scan counters).
 */
void begin_save_pak_scan(s8 slotIndex) {
    u8 *messageQueue;
u8 *__repair_phase_p;
    s32 z;

    *(s32 *)gSaveRequest = 0;
    gSaveRequest[4] = slotIndex;
    if (gSavePakScanViaQueue != 0) {
        messageQueue = gSineToggleQueue;
        send_message(messageQueue, (void *)D_80046380, 1);
    } else {
        messageQueue = gSaveMenuState;
        send_message(messageQueue, (void *)0, 1);
    }
    gSavePakScanViaQueue = 0;
    __repair_phase_p = gSaveMenuState;
    __repair_phase_p[0x3EB] = 0;
    *(s32 *)(__repair_phase_p + 0x3E0) = 0;
    __repair_phase_p[0x3E8] = 0;
    __repair_phase_p[0x3EC] = 0;
    *(s16 *)(__repair_phase_p + 0x3F6) = 0;
    *(s16 *)(__repair_phase_p + 0x3F8) = 0;
    *(s16 *)(__repair_phase_p + 0x3FC) = 0;
    *(s16 *)(__repair_phase_p + 0x3FA) = 0;
}
