/* machine draft (m2c) for sn-n64-281 -G0 -mips3 -O2 -mgas -meb -mcpu=VR4300 -mhard-float -mfp64, tried by autopilot */
#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))
#define M2C_ERROR(desc) (0)
#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif

M2C_UNK func_8011BA20(M2C_UNK *, M2C_UNK, M2C_UNK); /* extern */
M2C_UNK func_802244AC(void *, M2C_UNK);             /* extern */
M2C_UNK func_802397D0(s32);                         /* extern */
M2C_UNK func_8023981C(s32);                         /* extern */
M2C_UNK func_802398C8(s32, void *, s32);            /* extern */
M2C_UNK func_80239974(void *, M2C_UNK *, void *);   /* extern */
M2C_UNK func_80239AEC(void *, void *);              /* extern */
M2C_UNK func_80239C38(void *, M2C_UNK *);           /* extern */
M2C_UNK func_8025DD0C(s32, u8);                     /* extern */
M2C_UNK func_8025DD44(s32);                         /* extern */
extern s32 D_8002C1B0;
extern s32 D_8005EA2C;

void func_8025DD7C(void *arg0, s32 arg1, s32 arg3) {
    M2C_UNK sp10;
    M2C_UNK sp40;
    f32 temp_f11;
    s32 temp_a0_3;
    s32 temp_v0;
    void *temp_a0;
    void *temp_a0_2;
    void *temp_s1;

    func_8011BA20(&sp40, 0, 0x30);
    if ((M2C_FIELD(arg0, s32 *, 0x64) != 0) && (M2C_FIELD(arg0, s32 *, 0x80) != 0)) {
        temp_a0 = arg0 + 0x18;
        if (arg1 & 2) {
            func_80239C38(temp_a0, &sp10);
            temp_a0_2 = arg0 + 0x34;
            func_80239974(temp_a0_2, &sp10, temp_a0_2);
        } else {
            func_80239AEC(temp_a0, arg0 + 0x34);
        }
        temp_s1 = arg0 + 0x34;
        M2C_FIELD(temp_s1, f32 *, 0x24) = (f32) M2C_FIELD(arg0, f32 *, 0x24);
        M2C_FIELD(temp_s1, f32 *, 0x28) = (f32) M2C_FIELD(arg0, f32 *, 0x28);
        M2C_FIELD(temp_s1, f32 *, 0x2C) = (f32) M2C_FIELD(arg0, f32 *, 0x2C);
        temp_f11 = M2C_FIELD(arg0, f32 *, 0x30);
        M2C_FIELD(arg0, f32 *, 0x34) = (f32) (M2C_FIELD(arg0, f32 *, 0x34) * temp_f11);
        M2C_FIELD(temp_s1, f32 *, 4) = (f32) (M2C_FIELD(temp_s1, f32 *, 4) * temp_f11);
        M2C_FIELD(temp_s1, f32 *, 8) = (f32) (M2C_FIELD(temp_s1, f32 *, 8) * temp_f11);
        M2C_FIELD(temp_s1, f32 *, 0xC) = (f32) (M2C_FIELD(temp_s1, f32 *, 0xC) * temp_f11);
        M2C_FIELD(temp_s1, f32 *, 0x10) = (f32) (M2C_FIELD(temp_s1, f32 *, 0x10) * temp_f11);
        M2C_FIELD(temp_s1, f32 *, 0x14) = (f32) (M2C_FIELD(temp_s1, f32 *, 0x14) * temp_f11);
        M2C_FIELD(temp_s1, f32 *, 0x18) = (f32) (M2C_FIELD(temp_s1, f32 *, 0x18) * temp_f11);
        M2C_FIELD(temp_s1, f32 *, 0x1C) = (f32) (M2C_FIELD(temp_s1, f32 *, 0x1C) * temp_f11);
        M2C_FIELD(temp_s1, f32 *, 0x20) = (f32) (M2C_FIELD(temp_s1, f32 *, 0x20) * temp_f11);
        func_8025DD0C(M2C_FIELD(arg0, s32 *, 0x64), M2C_FIELD(arg0, u8 *, 0x70));
        if (arg1 & 4) {
            func_8025DD44(M2C_FIELD(arg0, s32 *, 0x64));
        }
        if (arg3 > 0) {
            temp_v0 = M2C_FIELD(arg0, s32 *, 0x80) + (arg3 * 0x10);
            M2C_FIELD(arg0, s32 *, 0x80) = temp_v0;
            D_8002C1B0 = temp_v0;
        } else {
            D_8002C1B0 = M2C_FIELD(arg0, s32 *, 0x80);
        }
        func_802397D0(D_8005EA2C + 0x3C);
        temp_a0_3 = D_8005EA2C + 0x3C;
        func_802398C8(temp_a0_3, temp_s1, temp_a0_3);
        func_802244AC(arg0, 1);
        func_8023981C(D_8005EA2C + 0x3C);
    }
}
