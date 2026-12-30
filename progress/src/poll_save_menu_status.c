extern u8 gSaveMenuActive, D_80059088, D_8004638C;
extern s32 D_8007E03C, D_8007E044, D_8007E050;
extern struct { s32 first, second, enabled, special; } D_8007E038;
s32 step_save_pak_scan(void);
void begin_save_pak_scan(s8);
void reportResult(void *, s32);
void poll_save_menu_status(void *arg0) {
    s32 value;
    if (gSaveMenuActive) {
        if (D_80059088 != 1) reportResult(arg0, D_8007E03C);
        return;
    }
    value = step_save_pak_scan();
    if (value == 0) {
        gSaveMenuActive = 1;
        return;
    }
    switch (value - 2) {
    case 4: D_8004638C = 1; begin_save_pak_scan(0); return;
    case 0: if (D_8007E03C) reportResult(arg0, D_8007E03C); return;
    case 1: if (D_8007E050) reportResult(arg0, D_8007E050); return;
    case 2: if (D_8007E038.enabled) reportResult(arg0, D_8007E038.special); return;
    case 3: if (D_8007E044) reportResult(arg0, D_8007E044); return;
    case 5: if (D_8007E038.first) reportResult(arg0, D_8007E038.first); return;
    }
}

