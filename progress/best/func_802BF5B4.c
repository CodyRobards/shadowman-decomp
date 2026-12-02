#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
extern s32 D_8002C1B0;
extern f32 D_80045440;
extern s32 D_80045624;
extern s32 D_8005EA2C;
extern s32 D_80072C18;
extern s32 D_80074BF4;
extern s32 D_800752D0;
extern s32 D_80075518;
extern u8 D_8007BDF8;
extern s32 D_8007BE14;
extern s32 D_8007BE38;
extern s32 D_8007BEA8;
s32 func_802244AC(void *, s32);
s32 func_8022C730(s16, s32, s32, s32);
s32 func_802397D0(s32, s32);
s32 func_8023981C(s32);
s32 func_802398C8(s32, s32, s32);
s32 func_8023AFD0(void *);
s32 func_8023B094(void *);
s32 func_80268AF8(s32);

void func_802BF5B4(void *arg0) {
    s32 __repair_store_0;
    s32 __repair_store_1;
    s32 __repair_store_2;
    f32 *__base_D_80045440;
    u8 sp10[0x130];
    s32 temp_a0;
    f32 temp_fv0;
    f32 temp_fv0f;
    f32 temp_fv1f;
    s32 temp_ret;
    s32 temp_s0;
    void *temp_s1;
    void *temp_v0;

    u8 *base75 = (u8 *)&D_80075518;
    __base_D_80045440 = &D_80045440;
    if ((D_80074BF4 & 2) && (*(s16 *)(base75 + 4) != 0xB0) && (D_8007BDF8 != 0) && (D_800752D0 == 0) && ((temp_s1 = (void *)M2C_FIELD(arg0, s32 *, 8), !((*__base_D_80045440) > 0.0f)) || (temp_v0 = (void *)((D_80072C18 << 6) + M2C_FIELD(&D_80075518, s32 *, 0x40)), temp_fv0f = M2C_FIELD(temp_v0, f32 *, 0x24) - M2C_FIELD(&D_8007BEA8, f32 *, 0), temp_fv1f = M2C_FIELD(temp_v0, f32 *, 0x28) - M2C_FIELD(&D_8007BEA8, f32 *, 4), temp_fv0 = M2C_FIELD(temp_v0, f32 *, 0x2C) - M2C_FIELD(&D_8007BEA8, f32 *, 8), !(((temp_fv0f * temp_fv0f) + (temp_fv1f * temp_fv1f) + (temp_fv0 * temp_fv0)) < (*__base_D_80045440))))) {
        __repair_store_0 = M2C_FIELD(&D_8007BE38, s32 *, 0);
        __repair_store_1 = M2C_FIELD(&D_8007BE38, s32 *, 4);
        __repair_store_2 = M2C_FIELD(&D_8007BE38, s32 *, 8);
        M2C_FIELD(temp_s1, s32 *, 0x24) = __repair_store_0;
        M2C_FIELD(temp_s1, s32 *, 0x28) = __repair_store_1;
        M2C_FIELD(temp_s1, s32 *, 0x2C) = __repair_store_2;
        func_802397D0(D_8005EA2C + 0x3C, M2C_FIELD(&D_8007BE38, s32 *, 0));
        func_8023AFD0(temp_s1);
        func_8023B094(temp_s1);
        func_802398C8(M2C_FIELD(&D_80075518, s32 *, 0x40) + (D_80072C18 << 6), (s32)temp_s1 + 0x34, (s32)sp10);
        temp_a0 = D_8005EA2C + 0x3C;
        func_802398C8(temp_a0, (s32)sp10, temp_a0);
        D_8002C1B0 = M2C_FIELD(temp_s1, s32 *, 0x80);
        func_802244AC(temp_s1, 1);
        func_8023981C(D_8005EA2C + 0x3C);
        temp_ret = func_80268AF8(3);
        temp_s0 = temp_ret / 1000;
        if (temp_s0 != D_8007BE14) {
            temp_ret = temp_s0;
            M2C_FIELD(temp_s1, s32 *, 0x80) = func_8022C730(*(s16 *)((temp_ret * 2) + D_80045624), M2C_FIELD(temp_s1, s32 *, 0x80), 0, temp_ret);
            D_8007BE14 = temp_ret;
        }
    }
}
