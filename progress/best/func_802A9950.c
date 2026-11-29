typedef s32 M2C_UNK;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
extern u32 m2c_bits;
extern f32 m2c_fbits;
M2C_UNK func_8023F58C(M2C_UNK *, f32 *, void *);
M2C_UNK func_8023F818(M2C_UNK *, M2C_UNK);
M2C_UNK func_8023FA1C(f32 *, f32 *, M2C_UNK *);
M2C_UNK func_8025D960(f32 *);
M2C_UNK func_802A5D00(void *, f32 *);
M2C_UNK func_802A6808();
M2C_UNK func_802AA3E0(f32, f32, void *);
extern M2C_UNK D_2177EC;
extern M2C_UNK D_80036DC0;
extern M2C_UNK D_80036DCC;
extern M2C_UNK D_8007DB88;

void func_802A9950(void *arg0) {
    s32 sp2C;
    s32 sp30;
    s32 sp34;
    s32 sp38;
    s32 sp3C;
    s32 sp40;
    s32 sp44;
    s32 sp48;
    f32 sp10;
    f32 sp1C;
    f32 sp20;
    f32 sp24;
    f32 sp28;
    f32 sp58;
    f32 sp5C;
    f32 sp60;
    f32 sp68;
    f32 sp6C;
    f32 sp70;
    M2C_UNK sp78;
    f32 *var_a2;
    f32 temp_fa0;
    f32 temp_fa1;
    f32 temp_fv0;
    f32 temp_fv1f;
    s32 var_a0;
    s32 var_a1;
    s32 var_v1;
    u32 *temp_s4;
    u32 *var_a3;
    u32 temp_v0_2;
    u32 var_t0;
    void *temp_v0;

    temp_s4 = M2C_FIELD(arg0, u32 **, 0xC);
    func_802A6808();
    if (M2C_FIELD(((M2C_FIELD(arg0, s32 *, 0x44) * 0x50) + M2C_FIELD(M2C_FIELD(arg0, M2C_UNK **, 8), s32 *, 8)), u8 *, 0x33) & 1) {
        M2C_FIELD(arg0, f32 *, 0x70) = (f32) (M2C_FIELD(arg0, f32 *, 0x70) - (M2C_FIELD(&D_8007DB88, f32 *, 4) * *(f32 *)0x21643C));
    }
    M2C_FIELD(arg0, f32 *, 0x84) = (f32) (M2C_FIELD(arg0, f32 *, 0x84) + M2C_FIELD(arg0, f32 *, 0x90));
    M2C_FIELD(arg0, f32 *, 0x88) = (f32) (M2C_FIELD(arg0, f32 *, 0x88) + M2C_FIELD(arg0, f32 *, 0x94));
    M2C_FIELD(arg0, f32 *, 0x8C) = (f32) (M2C_FIELD(arg0, f32 *, 0x8C) + M2C_FIELD(arg0, f32 *, 0x98));
    if (M2C_FIELD(arg0, u8 *, 0x50) & 2) {
        sp58 = M2C_FIELD(arg0, f32 *, 0x60) - M2C_FIELD(arg0, f32 *, 0x54);
        sp5C = M2C_FIELD(arg0, f32 *, 0x64) - M2C_FIELD(arg0, f32 *, 0x58);
        sp60 = M2C_FIELD(arg0, f32 *, 0x68) - M2C_FIELD(arg0, f32 *, 0x5C);
        sp68 = M2C_FIELD(arg0, f32 *, 0x6C);
        sp6C = M2C_FIELD(arg0, f32 *, 0x70);
        sp70 = M2C_FIELD(arg0, f32 *, 0x74);
        func_8025D960(&sp68);
        func_8023FA1C(&sp68, &sp58, &sp78);
        func_8023F818(&sp78, 0x3F7FCB92);
        func_8023F58C(&sp78, &sp68, arg0 + 0x6C);
        temp_fv1f = *(f32 *)0x216440;
        M2C_FIELD(arg0, f32 *, 0x6C) = (f32) (M2C_FIELD(arg0, f32 *, 0x6C) * temp_fv1f * M2C_FIELD(M2C_FIELD(&D_2177EC, M2C_UNK **, 0x328), f32 *, 0x1C));
        M2C_FIELD(arg0, f32 *, 0x70) = (f32) (M2C_FIELD(arg0, f32 *, 0x70) * temp_fv1f * M2C_FIELD(M2C_FIELD(&D_2177EC, M2C_UNK **, 0x328), f32 *, 0x1C));
        M2C_FIELD(arg0, f32 *, 0x74) = (f32) (M2C_FIELD(arg0, f32 *, 0x74) * temp_fv1f * M2C_FIELD(M2C_FIELD(&D_2177EC, M2C_UNK **, 0x328), f32 *, 0x1C));
    }
    func_802A5D00(arg0 + 0x6C, &sp28);
    temp_fa1 = M2C_FIELD(&D_80036DC0, f32 *, 4) * sp2C;
    sp10 = (M2C_FIELD(&D_80036DC0, f32 *, 0) * sp28) + temp_fa1 + (M2C_FIELD(&D_80036DC0, f32 *, 8) * sp30);
    M2C_FIELD(&sp10, f32 *, 4) = (f32) ((M2C_FIELD(&D_80036DC0, f32 *, 0) * sp34) + (M2C_FIELD(&D_80036DC0, f32 *, 4) * sp38) + (M2C_FIELD(&D_80036DC0, f32 *, 8) * sp3C));
    M2C_FIELD(&sp10, f32 *, 8) = (f32) ((M2C_FIELD(&D_80036DC0, f32 *, 0) * sp40) + (M2C_FIELD(&D_80036DC0, f32 *, 4) * sp44) + (M2C_FIELD(&D_80036DC0, f32 *, 8) * sp48));
    temp_fa0 = M2C_FIELD(&D_80036DCC, f32 *, 4) * sp2C;
    sp1C = (M2C_FIELD(&D_80036DCC, f32 *, 0) * sp28) + temp_fa0 + (M2C_FIELD(&D_80036DCC, f32 *, 8) * sp30);
    sp20 = (M2C_FIELD(&D_80036DCC, f32 *, 0) * sp34) + (M2C_FIELD(&D_80036DCC, f32 *, 4) * sp38) + (M2C_FIELD(&D_80036DCC, f32 *, 8) * sp3C);
    sp24 = (M2C_FIELD(&D_80036DCC, f32 *, 0) * sp40) + (M2C_FIELD(&D_80036DCC, f32 *, 4) * sp44) + (M2C_FIELD(&D_80036DCC, f32 *, 8) * sp48);
    if (temp_s4 != NULL) {
        var_t0 = 0;
        var_a3 = temp_s4;
        var_a2 = &sp10;
        var_a1 = 0;
        do {
            var_a0 = 4;
            var_v1 = 0x30;
            do {
                var_a0 -= 1;
                temp_v0 = (void *)(var_v1 + *(s32 *)(var_a1 + M2C_FIELD(temp_s4, s32 *, 0x20)));
                M2C_FIELD(temp_v0, s32 *, 0) = M2C_FIELD(temp_v0, s32 *, -0xC);
                M2C_FIELD(temp_v0, s32 *, 4) = M2C_FIELD(temp_v0, s32 *, -8);
                M2C_FIELD(temp_v0, s32 *, 8) = M2C_FIELD(temp_v0, s32 *, -4);
                var_v1 -= 0xC;
            } while (var_a0 != 0);
            M2C_FIELD(*(s32 *)(var_a1 + M2C_FIELD(temp_s4, s32 *, 0x20)), f32 *, 0) = M2C_FIELD(var_a2, f32 *, 0) + M2C_FIELD(arg0, f32 *, 0x54);
            M2C_FIELD(*(s32 *)(var_a1 + M2C_FIELD(temp_s4, s32 *, 0x20)), f32 *, 4) = (f32) (M2C_FIELD(var_a2, f32 *, 4) + M2C_FIELD(arg0, f32 *, 0x58));
            M2C_FIELD(*(s32 *)(var_a1 + M2C_FIELD(temp_s4, s32 *, 0x20)), f32 *, 8) = (f32) (M2C_FIELD(var_a2, f32 *, 8) + M2C_FIELD(arg0, f32 *, 0x5C));
            temp_v0_2 = *var_a3 + 1;
            *var_a3 = temp_v0_2;
            if (temp_v0_2 >= 6U) {
                *var_a3 = 5;
            }
            var_a3 += 1;
            var_a2 += 3;
            var_t0 += 1;
            var_a1 += 4;
        } while (var_t0 < 2U);
    }
    temp_fv0 = M2C_FIELD(arg0, f32 *, 0x30) - M2C_FIELD(&D_8007DB88, f32 *, 4);
    M2C_FIELD(arg0, f32 *, 0x30) = temp_fv0;
    if (temp_fv0 <= 0.0f) {
        M2C_FIELD(arg0, f32 *, 0x30) = 0.0f;
    }
    if (M2C_FIELD(arg0, f32 *, 0x30) <= 0.0f) {
        func_802AA3E0(temp_fa0, temp_fa1, arg0);
    }
}
