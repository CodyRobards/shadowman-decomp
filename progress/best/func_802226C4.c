extern u64 func_801168A0(void);
extern s32 func_8011E050(u32, u32, s32, s32);
extern f32 func_8011E0A0(u32, u32);
extern void func_802227F0(f32);
extern u8 D_8002C270[9];
extern u32 D_800590D0;
extern volatile u32 D_800590D4;

typedef union { u64 d; struct { u32 hi; u32 lo; } w; } U64W;

void func_802226C4(s32 arg0) {
    U64W r_1;
    U64W r_2;
    u32 hi, s1;
    u16 s0;
    f32 f;
    s32 a;
    u32 temp;

    a = arg0 & 0xFF;
    switch (a) {
    case 1:
        r_1.d = func_801168A0();
        D_800590D0 = r_1.w.hi;
        D_800590D4 = r_1.w.lo;
        break;
    case 2:
        r_2.d = func_801168A0();
        do { hi = r_2.w.hi; } while (0);
        do { do { do { do { s0 = hi - D_800590D0 - (r_2.w.lo < D_800590D4); } while (0); } while (0); } while (0); } while (0);
        do { s1 = r_2.w.lo - D_800590D4; } while (0);
        if (func_8011E050(s0, s1, 0, 0) > 0) {
            f = func_8011E0A0(s0, s1);
        } else {
            temp = s0 << 31;
            f = func_8011E0A0(s0 >> 1, (s1 >> 1) | temp);
            f = f + f;
        }
        if ((f * *(f32 *)0x200170) < *(f32 *)0x200174 && D_8002C270[0] != 0) {
            func_802227F0(*(f32 *)0x200178);
        }
        break;
    }
}
