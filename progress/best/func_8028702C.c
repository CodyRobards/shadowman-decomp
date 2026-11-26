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

M2C_UNK func_8010D6D8(M2C_UNK *, M2C_UNK *, u16 *); /* extern */
M2C_UNK *func_8010D6F8(void *, M2C_UNK *, u16);     /* extern */
s32 func_8010EA2C();                                /* extern */
s32 func_80113AD0();                       /* extern */
M2C_UNK func_8023A0DC(M2C_UNK, M2C_UNK, void *, M2C_UNK, f32 *, void *); /* extern */
extern M2C_UNK D_8003489C;
extern M2C_UNK D_800348E0;
extern M2C_UNK D_80034924;
extern M2C_UNK D_80034974;
extern M2C_UNK D_80034A58;
extern M2C_UNK D_80034A90;
extern M2C_UNK D_80034AC8;
extern M2C_UNK D_80034B00;
extern M2C_UNK D_80075598;

M2C_UNK *func_8028702C(void *arg0) {
    s32 sp70;
    M2C_UNK sp18;
    f32 sp68;
    u16 sp78;
    M2C_UNK *var_a1;
    M2C_UNK *var_a1_2;
    M2C_UNK *var_v0;
    s32 temp_hi;
    s32 temp_s0;
    s32 temp_s0_2;
    s32 temp_s2;
    s32 temp_v1;
    s32 temp_v1_2;
    s32 var_v0_2;
    u32 temp_a0_2;
    u8 temp_a0;
    void *temp_s1;

    sp78 = 0;
    if (M2C_FIELD(arg0, u8 *, 1) == 0) {
        return &D_80034A90;
    }
    temp_s1 = M2C_FIELD(arg0, M2C_UNK **, 0x120);
    temp_s2 = func_8010EA2C();
    temp_s0 = M2C_FIELD(temp_s1, u8 *, 0) + M2C_FIELD(temp_s1, u8 *, 1) + M2C_FIELD(temp_s1, u8 *, 2);
    temp_hi = func_80113AD0() % temp_s0;
    temp_a0 = M2C_FIELD(temp_s1, u8 *, 0);
    temp_s0_2 = temp_s2 & 0xFF;
    if ((u32) temp_hi < temp_a0) {
        switch (temp_s0_2) {                        /* switch 1; irregular */
            func_8010D6D8(&sp18, &D_8003489C, &sp78);
            func_8010D6D8(&sp18, &D_800348E0, &sp78);
            var_a1 = &D_80034924;
            goto block_23;
            func_8023A0DC(0, 0, arg0, 0x3F800000, &sp68, &D_80075598 + 4);
            if (!(((sp68 * M2C_FIELD(arg0, f32 *, 4)) + (sp70 * M2C_FIELD(arg0, f32 *, 0xC))) < 0.0f)) {
                var_v0_2 = func_80113AD0(&sp18);
                temp_v1 = var_v0_2;
                if (temp_v1 < 0) {
                    var_v0_2 = temp_v1 + 7;
                }
                if ((temp_v1 - ((var_v0_2 >> 3) * 8)) == temp_s0_2) {
                    goto block_11;
                }
                var_a1_2 = &D_80034B00;
            } else {
block_11:
                var_a1_2 = &D_80034A90;
            }
            func_8010D6D8(&sp18, var_a1_2, &sp78);
            var_a1 = &D_80034974;
            goto block_22;
        }
    } else {
        temp_a0_2 = temp_a0 + M2C_FIELD(temp_s1, u8 *, 1);
        if ((u32) temp_hi < temp_a0_2) {
            temp_v1_2 = temp_s2 & 0xFF;
            switch (temp_v1_2) {                    /* switch 2; irregular */
                var_a1 = &D_80034A58;
                goto block_22;
                var_a1 = &D_80034974;
                goto block_22;
            }
        } else if ((u32) temp_hi < (u32) (temp_a0_2 + M2C_FIELD(temp_s1, u8 *, 2))) {
            var_a1 = &D_80034AC8;
block_22:
block_23:
            func_8010D6D8(&sp18, var_a1, &sp78);
        }
    }
    var_v0 = func_8010D6F8(arg0, &sp18, sp78);
    if (var_v0 == NULL) {
        var_v0 = &D_80034B00;
    }
    return var_v0;
}
