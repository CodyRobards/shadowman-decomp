s32 func_802D3A80(void);
extern u8 D_800311A0[];
extern s32 gLevelId;
extern u8 gAreaId;
extern u8 gEffectState[];

void func_8026EC98(void) {
    u8 *p = gEffectState;
    if (p[0x8C] == 3) {
        gAreaId = D_800311A0[gLevelId * 3 + 2];
        p[0x8C] = 2;
    }
    if (p[6] == 0) {
        func_802D3A80();
    }
}

