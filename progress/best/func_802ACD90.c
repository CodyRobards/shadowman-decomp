typedef struct { s32 w0; s32 w1; s32 w2; } Words3;

s32 func_802968C0(s32, f32);
s32 func_80296738(s32);
void func_8025DAB8(void *, void *);
void func_8025DCDC(u8, s32, s32, s32);
void func_8025DD7C(void *, s32, s32, s32);
f32 func_802A65D0(void *, f32, f32);
extern s32 D_8002C644;

void func_802ACD90(void *arg0) {
    s32 sp10[6];
    Words3 sp28;
    Words3 sp34;
    f32 sp40;
    s32 sp44;
    f32 sp68;
    f32 sp6C;
    f32 sp70;
    s32 sp74;
    s32 sp78;
    s32 sp7C;
    s32 sp80;
    s32 sp90;
    u8 pad[0x50];
    f32 f;
    f32 k;

    if (0) pad[0] = 0;
    sp34 = *(Words3 *)((s8 *)arg0 + 0x54);
    sp28 = *(Words3 *)((s8 *)arg0 + 0x84);
    sp74 = func_802968C0(0, 0);
    sp7C = 0;
    sp78 = 0;
    if (*((s8 *)arg0 + 0x51) == 0) {
        sp80 = 0xFF;
    } else {
        f = (*(f32 *)((s8 *)arg0 + 0x30) / *(f32 *)((s8 *)arg0 + 0x2C)) * *(f32 *)0x216638;
        k = *(f32 *)0x21663C;
        if (k <= f) {
            sp80 = (u8)((s32)(f - k) | 0x80000000);
        } else {
            sp80 = (u8)(s32)f;
        }
    }
    sp90 = func_80296738(D_8002C644);
    if (sp90 != 0) {
        do { if (*((s8 *)arg0 + 0x51) == 0) {
            sp40 = func_802A65D0(arg0, 0.35f, 0.9f);
        } else {
            sp40 = *(f32 *)0x216640;
        } } while (0);
        func_8025DAB8(&sp28, &sp44);
        sp70 = 0.0f;
        sp6C = 0.0f;
        sp68 = 0.0f;
        func_8025DCDC(sp80, 0xFF, 0xFF, 0xFF);
        func_8025DD7C(sp10, 6, 6, -1);
    }
}
