extern s32 D_8002C794;
s32 func_80296738(s32 arg0);
s32 func_802968C0(s32 arg0, f32 arg1);
f32 func_802A65D0(void *arg0, f32 arg1, f32 arg2);
s32 func_802A5D00(void *arg0, void *arg1);
void func_8025DCDC(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void func_8025DD7C(void *arg0, s32 arg1, s32 arg2, s32 arg3);

void func_802A9474(void *arg0) {
    s32 sp10[34];
    u8 pad[8];
#define sp28 (*(f32 *)((u8 *)sp10 + 0x18))
#define sp2C (*(f32 *)((u8 *)sp10 + 0x1C))
#define sp30 (*(f32 *)((u8 *)sp10 + 0x20))
#define sp34 (*(s32 *)((u8 *)sp10 + 0x24))
#define sp38 (*(s32 *)((u8 *)sp10 + 0x28))
#define sp3C (*(s32 *)((u8 *)sp10 + 0x2C))
#define sp40 (*(f32 *)((u8 *)sp10 + 0x30))
#define sp44 (*(s32 *)((u8 *)sp10 + 0x34))
#define sp74 (*(s32 *)((u8 *)sp10 + 0x64))
#define sp78 (*(s32 *)((u8 *)sp10 + 0x68))
#define sp7C (*(s32 *)((u8 *)sp10 + 0x6C))
#define sp80 (*(u8 *)((u8 *)sp10 + 0x70))
#define sp90 (*(s32 **)((u8 *)sp10 + 0x80))
    f32 temp_fv0;
    f32 temp_fv0f;
    s32 temp_v0;
    s32 hi;
    register s32 var_s1;

    if (0) pad[0] = 0;
    temp_fv0 = (*(f32 *)((u8 *)arg0 + 0x30) / *(f32 *)((u8 *)arg0 + 0x2C)) * *(f32 *)0x216408;
    temp_fv0f = *(f32 *)0x21640C;
    if (!(temp_fv0f <= temp_fv0)) {
        var_s1 = (s32)temp_fv0 & 0xFF;
    } else {
        hi = (s32)(temp_fv0 - temp_fv0f) | 0x80000000;
        sp34 = hi;
        var_s1 = hi & 0xFF;
    }
    if (var_s1 != 0) {
        temp_v0 = func_80296738(D_8002C794);
        sp90 = (s32 *)temp_v0;
        if (temp_v0 != 0) {
            sp90 = (s32 *)(temp_v0 + ((s32)*(f32 *)((u8 *)arg0 + 0x60) * 0x10));
            sp34 = *(s32 *)((u8 *)arg0 + 0x54);
            sp38 = *(s32 *)((u8 *)arg0 + 0x58);
            sp3C = *(s32 *)((u8 *)arg0 + 0x5C);
            sp74 = func_802968C0(0x15, 0);
            sp30 = 0.0f;
            sp28 = 0.0f;
            sp7C = 0;
            sp78 = 0;
            sp80 = 0xFF;
            sp2C = *(f32 *)0x216410;
            sp40 = func_802A65D0(arg0, 1.0f, 0.95f);
            func_802A5D00((u8 *)arg0 + 0x6C, &sp44);
            func_8025DCDC(var_s1, var_s1, var_s1, var_s1);
            func_8025DD7C(sp10, 6, 0x46, -1);
        }
    }
}
