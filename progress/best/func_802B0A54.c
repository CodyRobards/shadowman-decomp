s32 func_80296738(s32);
s32 func_802968C0(s32, s32);
f32 func_802A65D0(void *, f32, f32);
void func_802A5D00(void *, s32 *);
void func_8025DD7C(void *, s32, s32, s32);
extern s32 D_8002C7B4;

typedef struct { s32 a; s32 b; s32 c; } Words3;

void func_802B0A54(u8 *arg0) {
    u8 sp10[0x18];
    f32 sp28[3];
    Words3 sp34;
    f32 sp40;
    char sp44[0x30];
    s32 sp74[3];
    s8 sp80;
    s32 sp90;
    f32 z;
    s32 temp_v0;

    temp_v0 = func_80296738(D_8002C7B4);
    sp90 = temp_v0;
    if (temp_v0 != 0) {
        z = 0.0f;
        do { sp34 = *(Words3 *)(arg0 + 0x54); } while (0);
        sp74[0] = func_802968C0(0x17, 0);
        sp28[2] = z;
        sp28[0] = z;
        sp74[1] = 0;
        sp74[2] = 0;
        sp80 = 0xFF;
        sp28[1] = *(f32 *)0x2168B8;
        sp40 = func_802A65D0(arg0, 0.45f, 0.85f);
        func_802A5D00(arg0 + 0x6C, sp44);
        func_8025DD7C(sp10, 2, 6, -1);
    }
}
