extern void *D_800707A4;
extern s32 D_8007DC30;
s32 func_8022B090(void);
s32 func_8022B588(void *);
s32 func_80245614(void *);
s32 func_80245684(void *);
void *func_8029A6B8(void);
s32 func_802BD3C8(f32 *, s8);

s32 func_80244F0C(void *arg0) {
    f32 sp10[3];
    f32 sp20[3];
    f32 t2, t3, t4, t7, t3b;
    s32 state;
    void *a;
    void *v;

    state = *(s32 *)((u8 *)arg0 + 8);
    switch ((u32)state) {
    case 1:
        func_8022B588(&D_8007DC30);
        func_8022B090();
        if (func_80245684(arg0) != 0) {
            if (*(s32 *)((u8 *)arg0 + 0x38) == state) {
                if (D_800707A4 == NULL || *(f32 *)((u8 *)D_800707A4 + 0x54) <= *(f32 *)0x20291C) {
                    a = *(void **)((u8 *)arg0 + 0xC);
                    v = (u8 *)a + 0x34;
                    sp10[0] = 0.0f;
                    sp10[1] = *(f32 *)0x202920;
                    sp10[2] = *(f32 *)0x202924;
                    t3 = sp10[1];
                    t4 = sp10[2];
                    t2 = t3 * *(f32 *)((u8 *)v + 4) + t4 * *(f32 *)((u8 *)v + 8);
                    sp20[0] = t2 + *(f32 *)((u8 *)a + 0x58);
                    t7 = t3 * *(f32 *)((u8 *)v + 0x10) + t4 * *(f32 *)((u8 *)v + 0x14);
                    sp20[1] = t7 + *(f32 *)((u8 *)a + 0x5C);
                    t3b = t3 * *(f32 *)((u8 *)v + 0x1C) + t4 * *(f32 *)((u8 *)v + 0x20);
                    sp20[2] = t3b + *(f32 *)((u8 *)a + 0x60);
                    func_802BD3C8(sp20, *(s8 *)((u8 *)a + 0x71));
                    *(s32 *)((u8 *)arg0 + 8) = 3;
                    *(s32 *)((u8 *)arg0 + 0x38) = 0;
                }
            } else {
                D_800707A4 = func_8029A6B8();
                *(s32 *)((u8 *)arg0 + 0x38) = state;
            }
        }
        break;
    case 0:
        *(s32 *)((u8 *)arg0 + 0x38) = 0;
        break;
    case 3:
        func_80245614(arg0);
        break;
    default:
        break;
    }
    return 1;
}
