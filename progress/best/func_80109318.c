typedef s32 M2C_UNK;
typedef s16 (*Callback)(s16);
extern s32 func_80108908(s16, s32, s32, s32, f32, s32);
extern s32 func_80108D1C(void *, s32);
extern s32 func_80108DA8(void *, s32);
extern s32 func_80109404(void);
extern s32 func_80109430(void);
extern u8 D_8001E5B0[];
void func_80109318(s16 arg0, s32 arg1, s32 arg2) {
    u8 sp18[16];
    Callback cb1, cb2;
    s16 index;
    u8 *entry;
    index = arg0;
    if ((u16)index < 0x1ff) {
        entry = D_8001E5B0 + arg0 * 12;
        cb1 = *(Callback *)(entry + 4);
        if (cb1 != 0) index = cb1(arg0);
        cb2 = *(Callback *)(entry + 8);
        if (cb2 != 0) index = cb2(index);
        if ((u16)index >= 0x1ff) { func_80109430(); return; }
        if (arg1 != 0) {
            func_80108DA8(sp18, arg1);
            func_80108D1C(sp18, *(s32 *)(D_8001E5B0 + index * 12));
            func_80109404();
            return;
        }
        func_80108908(index, 0, 0x3f, 0x7530, *(f32 *)0x10068c, (arg2 & 0xFF));
        return;
    }
    func_80109430();
}
