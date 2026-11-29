s32 func_8010EE1C(void *, void *, void *);
void func_80267F78(f32, s32, s32, s32);
extern u8 D_212078[];
extern s32 D_8006A4FC;
extern u8 *D_8007AFF8;
extern u8 *D_8007B1E0;

void func_80287608(void) {
    u8 *__base_D_212078;
    s32 v;
    s32 w;

    if (D_8007B1E0[0x66] == 0) {
        v = func_8010EE1C(D_8007B1E0 + 0x164, D_8007B1E0 + 0x158, D_8007B1E0 + 0x140);
        if (v <= 0) {
            w = func_8010EE1C(D_8007B1E0 + 0x140, D_8007B1E0 + 0x14C, D_8007B1E0 + 0x164);
            if (w <= 0) {
                return;
            }
            v = w;
        }
        __base_D_212078 = D_212078;
        func_80267F78((f32)((__base_D_212078 + D_8007AFF8[0x40] * 0x6C)[0x24] * 0x64), D_8006A4FC + 0x24, 7, v + 0x16);
        D_8007B1E0[0x66] = 1;
    }
}
