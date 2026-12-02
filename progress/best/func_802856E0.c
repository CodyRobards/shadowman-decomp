extern u16 D_80052776;
extern void *D_8006A4FC;
extern u8 *D_8007AFF8;
extern u8 D_212078[];
f32 func_80271DE0(f32, f32, f32);
void func_80270090(s32);

void func_802856E0(void) {
    f32 fs0, fv1, fs1;
    u16 t;
    void *ptr;
    u8 *cfg;

    ptr = D_8007AFF8;
    t = *(u16 *)(ptr + 0x9C) - D_80052776;
    *(u16 *)(ptr + 0x9C) = t;
    if ((s16)t <= 0) {
        void *temp;
        fs1 = *(f32 *)0x214E9C;
        *(u16 *)(D_8007AFF8 + 0x9C) = 0xA;
        cfg = (void *)(D_212078); temp = (void *)((char *)cfg + (s32)(D_8007AFF8[0x40] * 0x6C)); cfg = temp;
        fs0 = func_80271DE0(*(f32 *)0x214E98, *(f32 *)(cfg + 0x30), fs1);
        if (fs0 == 0.0f) fs0 = fs1;
        fv1 = func_80271DE0(*(f32 *)0x214EA0, *(f32 *)(cfg + 0x30), fs1);
        if (fv1 == 0.0f) fv1 = fs1;
        do { do { do { do { if (fs0 < fs1 || fv1 < fs1) {
            do { if (*(f32 *)0x214EA4 < fabsf(fs0 - fv1) || *(f32 *)(D_8007AFF8 + 0xBC) < *(f32 *)0x214EA8) {
                *(f32 *)(D_8007AFF8 + 0xBC) = (fs0 < fv1) ? *(f32 *)0x214EAC : *(f32 *)0x214EB0;
            } } while (0);
            *(f32 *)((u8 *)D_8006A4FC + 0x1C) += *(f32 *)(D_8007AFF8 + 0xBC);
            func_80270090(2);
        } } while (0); } while (0); } while (0); } while (0);
    }
}
