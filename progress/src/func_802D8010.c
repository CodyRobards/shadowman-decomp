extern s32 D_8007DB68[];
extern s32 gFonts[];
extern char D_8004635C[];
extern char D_25C440[];
extern char D_2D810C[];
extern s8 gCurrentViewChanged;
extern char *gCurrentView;
extern s32 gPendingOtherModeLMask;
extern s16 D_8007DB74;
extern u8 gEffectState[];
void func_8022AD94(s32);
void memBlockFree(s32);
void func_8022AD04(void *, s32);
void func_801042FC(void);
void build_gamma_lut(void);
void func_802255C0(void);

void func_802D8010(void) {
    func_8022AD94(D_8007DB68[0]);
    memBlockFree(D_8007DB68[2]);
    memBlockFree(gFonts[3]);
    gFonts[3] = 0;
    func_8022AD04(D_8004635C, 1);
    func_801042FC();
    build_gamma_lut();
    func_802255C0();
    gPendingOtherModeLMask &= ~0x80;
    if (D_8007DB68[3] & 0x8000) {
        gCurrentViewChanged = 1;
        gCurrentView = D_2D810C;
    } else {
        gCurrentViewChanged = 1;
        gCurrentView = D_25C440;
    }
    if (gEffectState[2] == 0 && gEffectState[0x8C] != 5) {
        gEffectState[4] = 0;
    }
    D_8007DB74 = 0;
}

