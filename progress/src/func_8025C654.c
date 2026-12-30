typedef s8 s8_t;
extern void func_802D0850(s32, ...);
extern void func_802D3C90(s32);
extern void func_802D3CC4(void);
extern void func_8026E334(void);
extern void func_8026E43C(s32);
extern void func_8025FFF4(void);
extern s32 D_800305B8;
extern s32 gQueuedActors;
extern s32 gEffectTriggerDone;
extern s32 gLastEffectChangeTrigger;
extern s8 gEntryTotals;
extern s8 gEffectState[];
extern u8 gGameMode;
extern u8 D_80000320;
extern u8 D_80000321;
extern u8 D_20A020[];
void func_8025C654(void) {
    u32 mode;
    func_802D0850(D_20A020);
    gLastEffectChangeTrigger = -1;
    mode = gGameMode;
    switch (mode) {
    case 0:
        gEffectState[1] = 0;
        func_8026E43C((u8)gEffectState[0x8D]);
        func_8026E334();
        gEffectState[0x8C] = 2;
        gEffectState[1] = 0;
        gQueuedActors = -1;
        *(s32 *)((u8 *)&gQueuedActors + 4) = -1;
        gEffectState[0] = gEntryTotals;
        break;
    case 1:
        func_8026E334();
        gEffectState[0x8C] = 2;
        gEffectState[0] = gEntryTotals;
        break;
    case 3:
        gEffectState[0x8D] = 0;
        gEffectState[0] = D_80000321;
        func_8026E43C(0);
        func_8025FFF4();
        break;
    case 4:
        func_8026E43C(0);
        func_802D3C90(D_800305B8);
        gEffectState[0] = gEntryTotals;
        break;
    case 5:
        func_8026E43C(0);
        func_802D3CC4();
        gEffectState[0] = gEntryTotals;
        break;
    default:
        break;
    }
    gEffectTriggerDone = 0;
    *(s16 *)&D_80000320 = (s8)gEffectState[0];
}
