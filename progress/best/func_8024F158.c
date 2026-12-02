typedef struct { s32 i0; f32 f; s32 i2; } Triple;
f32 func_802403D4(s32 *, s32 *, f32, s32);
void func_80266D74(s32, s32 *);
extern f32 D_80074BC0;
extern s32 D_8006A588;
extern s32 D_24F0E4;

void func_8024F158(void *arg0) {
    u8 *s0;
    s32 s1;
    s32 s2;
    Triple sp10;
    Triple sp20;
    f32 fv;
    f32 fs0;

    s0 = *(u8 **)((u8 *)arg0 + 8);
    s1 = 0;
    if (*(f32 *)(s0 + 0x10) < 0.0f) {
        if (*(s16 *)((u8 *)arg0 + 0x14) == 0x17B) {
            if (*(f32 *)0x2030E8 <= *(f32 *)(s0 + 0x10)) {
                s1 = 1;
            }
        }
        s2 = *(s16 *)(s0 + 0x7E);
        *(u16 *)(s0 + 0x7E) = *(u16 *)(s0 + 0x7E) & 0xFFFE;
        *(f32 *)(s0 + 0x10) = *(f32 *)(s0 + 0x10) - D_80074BC0;
        sp10.i0 = *(s32 *)(s0 + 0x24);
        sp10.f = *(f32 *)(s0 + 0x28) + *(f32 *)(s0 + 0x10);
        sp10.i2 = *(s32 *)(s0 + 0x2C);
        fs0 = *(f32 *)0x2030EC;
        sp20.i0 = *(s32 *)(s0 + 0x24);
        sp20.f = *(f32 *)(s0 + 0x28) + fs0;
        sp20.i2 = *(s32 *)(s0 + 0x2C);
        fv = func_802403D4((s32 *)&sp20, (s32 *)&sp10, 1.0f, sp20.i0);
        if (fv != 0.0f) {
            if (D_8006A588 != 0) {
                if (fs0 < fv) {
                    *(f32 *)(s0 + 0x28) = *(f32 *)(s0 + 0x28) - (fv - fs0);
                }
                *(f32 *)(s0 + 0x10) = 0.0f;
            }
        } else {
            if (D_8006A588 != 0) {
                *(f32 *)(s0 + 0x10) = 0.0f;
            } else {
                *(f32 *)(s0 + 0x28) = *(f32 *)(s0 + 0x28) + *(f32 *)(s0 + 0x10);
            }
        }
        *(s16 *)(s0 + 0x7E) = s2;
        if (s1 != 0) {
            func_80266D74(2, &D_24F0E4);
        }
    }
}
