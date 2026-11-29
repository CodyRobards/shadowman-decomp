extern char D_80075518[];
extern char D_80036B1C[];
s32 func_80113AD0(void);
f32 func_8022EC3C(f32);
s32 func_8023E724(void *, s32, void *, void *);
s32 func_80299D50(s32, void *, void *, f32, f32, s32);
s32 func_8029B14C(void *, void *, f32, f32, s32);
void func_802A5B90(void);

void func_802A5A30(void) {
    s32 sp18[4];
    f32 sp28[3];
    s32 i;
    char *base;
    float temp;

    base = D_80075518;
    i = 0;
    if (*(s16 *)(base + 0x3E) > 0) {
        do {
            if ((func_80113AD0() % 10) >= 5) {
                temp = 0.0f;
                do { func_8023E724(D_80075518, i, D_80036B1C, sp18);
                sp28[2] = temp;
                sp28[1] = temp;
                sp28[0] = func_8022EC3C(*(f32 *)0x216288) + *(f32 *)0x21628C;
                if ((func_80113AD0() % 10) >= 5) {
                    func_8029B14C(sp18, sp28, 0.9f, 15.0f, 2);
                    func_802A5B90();
                    return;
                }
                func_80299D50(0x2C, sp18, sp28, func_8022EC3C(*(f32 *)0x216290) + *(f32 *)0x216284, func_8022EC3C(*(f32 *)0x216294) + *(f32 *)0x216284, 1); } while (0);
                if ((func_80113AD0() % 10) >= 9) {
                    func_80299D50(0x2B, sp18, sp28, func_8022EC3C(*(f32 *)0x216298) + *(f32 *)0x21629C, func_8022EC3C(*(f32 *)0x2162A0) + *(f32 *)0x2162A4, 1);
                }
            }
            i++;
        } while (i < *(s16 *)(base + 0x3E));
    }
}
