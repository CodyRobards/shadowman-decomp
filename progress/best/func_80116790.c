extern s32 func_80118330(void);
extern void func_80118350(s32);
extern u8 D_0011821C[];
extern void *D_800285DC;
void func_80116790(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    u8 *b = (u8 *)arg0;
    void **q;
    s32 t;
    *(s64 *)(b + 0x38) = arg3;
    *(s64 *)(b + 0x100) = (s32)D_0011821C;
    *(s32 *)(b + 0x14) = arg1;
    *(s32 *)(b + 0) = 0;
    *(s32 *)(b + 8) = 0;
    *(s32 *)(b + 0x11C) = arg2;
    *(s32 *)(b + 0x118) = 0x0400FF03;
    *(s32 *)(b + 0x128) = 0x3F;
    *(s32 *)(b + 0x12C) = 0x01000800;
    *(s32 *)(b + 0x18) = 0;
    *(s16 *)(b + 0x10) = 1;
    *(s16 *)(b + 0x12) = 0;
    *(s32 *)(b + 4) = arg5;
    *(s64 *)(b + 0xF0) = (s64)arg4 - 0x10;
    t = func_80118330();
    q = &D_800285DC;
    *(void **)(b + 0xC) = *q;
    *q = arg0;
    func_80118350(t);
}
