extern s32 D_8002C1B0;
extern s32 D_8002C754;
extern u8 D_800619F0[];
s32 func_80296738(s32);
s32 func_802968C0(s32, s32);
void func_8022E848(void *, void *, f32, s32, s32, s32, s32, void *);
void func_8025DAB8(s32 *, s32 *);
void func_8025DCDC(u8, s32, s32, s32);
void func_8025DD7C(s32 *, s32, s32, s32);

void func_802AE290(u8 *arg0) {
    u32 *s1;
    s32 v;
s32 __repair_result_v;
    u32 n;
    u32 i;
    s32 s2;
    s32 s3;
    s32 a3;
    s32 sp20[6];
    s32 sp38[3];
    s32 sp44[3];
    f32 sp50;
    char sp54[0x30];
    s32 sp84[3];
    u8 sp90;
    s32 spA0;
    s32 a1;
    f32 f;
    f64 d;

    s1 = *(u32 **)(arg0 + 0xC);
    __repair_result_v = func_80296738(0x26);
    D_8002C1B0 = __repair_result_v;
    if (__repair_result_v == 0) {
        return;
    }
    if (*(s8 *)(arg0 + 0x51) != 2) {
        if (s1 == NULL) {
            return;
        }
        n = *s1;
        if (n == 0 || n - 1 == 0) {
            return;
        }
        i = 0;
        s2 = 8;
        s3 = 0x14;
        do {
            a3 = 0;
            if (i != 0) {
                a3 = 3;
                if (i != *s1 - 2) {
                    a3 = 1;
                }
            }
            v = 0x20 - ((i << 5) / *s1);
            d = (f64)v;
            if (v < 0) {
                d = d + *(f64 *)0x216700;
            }
            f = (f32)d;
            func_8022E848((u8 *)s1 + s2, (u8 *)s1 + s3, f, a3, 0xFF, 0x46, 0, D_800619F0);
            s3 += 0xC;
            i += 1;
            s2 += 0xC;
        } while (i < *s1 - 1);
    } else {
        spA0 = func_80296738(D_8002C754);
        if (spA0 == 0) {
            return;
        }
        sp44[0] = *(s32 *)(arg0 + 0x54);
        sp44[1] = *(s32 *)(arg0 + 0x58);
        sp44[2] = *(s32 *)(arg0 + 0x5C);
        sp38[0] = *(s32 *)(arg0 + 0x84);
        sp38[1] = *(s32 *)(arg0 + 0x88);
        sp38[2] = *(s32 *)(arg0 + 0x8C);
        sp84[0] = func_802968C0(0x11, 0);
        sp90 = 0xFF;
        sp50 = *(f32 *)0x216708 - ((*(f32 *)(arg0 + 0x30) / *(f32 *)(arg0 + 0x2C)) * *(f32 *)0x216708);
        func_8025DAB8(sp38, sp54);
        f = (*(f32 *)(arg0 + 0x30) / *(f32 *)(arg0 + 0x2C)) * *(f32 *)0x21670C;
        if (*(f32 *)0x216710 <= f) {
            a1 = (s32)(f - *(f32 *)0x216710) | 0x80000000;
        } else {
            a1 = (s32)f;
        }
        a1 &= 0xFF;
        func_8025DCDC(sp90, a1, a1, a1);
        func_8025DD7C(sp20, 6, 0x46, -1);
    }
}
