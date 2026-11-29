typedef s32 M2C_UNK;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
void func_80227B30();
s32 func_80104CFC(s32, s16);
u32 func_80104EA4(s32);
u32 func_802364D0();
s32 func_8023904C();
extern s32 D_8005E9C0;
extern s32 D_8005E9D4;
extern s32 D_80074CF0;
extern s32 D_8005E9FC;
extern u32 D_8004DF44;
extern s32 D_8005EA14;

void func_802CF620(void *arg0) {
    func_80227B30();
    D_8005E9C0 = 0;
    D_8005E9D4 = 0;
    D_80074CF0 = 0;
    D_8005E9FC = func_80104CFC(M2C_FIELD(arg0, s32 *, 0x10), M2C_FIELD(arg0, s16 *, 0x14));
    func_802364D0(D_8005E9FC);
    D_8004DF44 = -1U;
    D_8005EA14 = func_8023904C();
}
