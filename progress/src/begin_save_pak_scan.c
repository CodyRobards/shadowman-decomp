s32 sendMessage(void *, s32, s32);
extern u8 D_8004638C;
extern u8 gSineToggleQueue[];
extern u8 D_80046380[];
extern u8 gSaveRequest[];
extern u8 gSaveMenuState[];

void begin_save_pak_scan(s8 arg0) {
    u8 *p;
u8 *__repair_phase_p;
    s32 z;

    *(s32 *)gSaveRequest = 0;
    gSaveRequest[4] = arg0;
    if (D_8004638C != 0) {
        p = gSineToggleQueue;
        sendMessage(p, (s32)D_80046380, 1);
    } else {
        p = gSaveMenuState;
        sendMessage(p, (s32)0, 1);
    }
    D_8004638C = 0;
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

