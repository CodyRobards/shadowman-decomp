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

M2C_UNK func_8022954C(M2C_UNK *);                   /* extern */
M2C_UNK func_8022961C(M2C_UNK *, void *);           /* extern */
M2C_UNK func_802299E8(void *, f32);                 /* extern */
void *func_80229BF8(M2C_UNK *);                     /* extern */
void *func_80229EDC(void *, void *);                /* extern */
void *func_80229F2C(void *, void *);                /* extern */
M2C_UNK func_8022A3B4(M2C_UNK *, s16, s16, s32, void *, s32); /* extern */
M2C_UNK func_8022A7EC(M2C_UNK *, s32, s16);         /* extern */
M2C_UNK func_8022A984(M2C_UNK *, s32, s16);         /* extern */
extern M2C_UNK D_80058F08;
extern s32 D_800590C0;
extern M2C_UNK D_800596B0;

void *func_80229F98(void) {
    M2C_UNK (*temp_v0)(M2C_UNK *);
    M2C_UNK (*temp_v0_2)(M2C_UNK *);
    f32 var_a1;
    s16 var_a2;
    s32 var_v0_2;
    u16 temp_s1;
    void *temp_a0;
    void *temp_a0_2;
    void *temp_s0;
    void *temp_s0_2;
    void *var_s1;
    void *var_v0;

    var_s1 = NULL;
    if (!(M2C_FIELD(&D_800596B0, u16 *, 0x36) & 0x800) || (M2C_FIELD(&D_800596B0, u16 *, 0x36) = (u16) (M2C_FIELD(&D_800596B0, u16 *, 0x36) & 0xF7FF), var_v0 = NULL, (func_80229BF8(&D_800596B0) != NULL))) {
        temp_s0 = M2C_FIELD(&D_800596B0, M2C_UNK **, 0x28);
        if (temp_s0 != NULL) {
            temp_v0 = M2C_FIELD(temp_s0, M2C_UNK (**)(M2C_UNK *), 0x18);
            if (temp_v0 != NULL) {
                temp_v0(&D_800596B0);
            }
            if (M2C_FIELD(temp_s0, s32 *, 4) != 0) {
                var_s1 = M2C_FIELD(temp_s0, M2C_UNK **, 8);
                if (!(M2C_FIELD(&D_800596B0, u16 *, 0x36) & 0x80)) {
                    if (D_800590C0 & 0x40800) {
                        var_s1 = func_80229F2C(temp_s0, var_s1);
                    } else if (D_800590C0 & 0x80400) {
                        var_s1 = func_80229EDC(temp_s0, var_s1);
                    }
                    M2C_FIELD(temp_s0, M2C_UNK **, 8) = var_s1;
                    if ((D_800590C0 & 0x4000) && !(M2C_FIELD(&D_800596B0, u16 *, 0x36) & 0x80) && !(M2C_FIELD(temp_s0, u8 *, 0x14) & 1)) {
                        func_8022954C(&D_800596B0);
                    }
                    if (!(M2C_FIELD(var_s1, u16 *, 0x1E) & 0x80)) {
                        if ((D_800590C0 & 0x9000) && !(M2C_FIELD(&D_800596B0, u16 *, 0x36) & 0x80)) {
                            func_8022961C(&D_800596B0, var_s1);
                        }
                        temp_a0 = M2C_FIELD(var_s1, M2C_UNK **, 0x28);
                        if (temp_a0 != NULL) {
                            if (M2C_FIELD(temp_a0, u16 *, 8) & 0x10) {
                                if (M2C_FIELD(&D_80058F08, s32 *, 0x1A8) & 0x10200) {
                                    func_802299E8(temp_a0, -M2C_FIELD(temp_a0, f32 *, 0xC));
                                }
                                var_v0_2 = M2C_FIELD(&D_80058F08, s32 *, 0x1A8);
                            } else {
                                if (M2C_FIELD(&D_80058F08, s32 *, 0x1B8) & 0x10200) {
                                    func_802299E8(temp_a0, -M2C_FIELD(temp_a0, f32 *, 0xC));
                                }
                                var_v0_2 = M2C_FIELD(&D_80058F08, s32 *, 0x1B8);
                            }
                            if (var_v0_2 & 0x20100) {
                                temp_a0_2 = M2C_FIELD(var_s1, M2C_UNK **, 0x28);
                                func_802299E8(temp_a0_2, M2C_FIELD(temp_a0_2, f32 *, 0xC));
                            }
                            if (D_800590C0 & 1) {
                                var_a1 = M2C_FIELD(M2C_FIELD(var_s1, M2C_UNK **, 0x28), f32 *, 0xC);
                                goto block_33;
                            }
                            if (D_800590C0 & 2) {
                                var_a1 = -M2C_FIELD(M2C_FIELD(var_s1, M2C_UNK **, 0x28), f32 *, 0xC);
block_33:
                                func_802299E8(M2C_FIELD(var_s1, M2C_UNK **, 0x28), var_a1);
                            }
                        }
                    }
                }
            }
            if (M2C_FIELD(&D_800596B0, u16 *, 0x36) & 0x100) {
                func_8022A7EC(&D_800596B0, M2C_FIELD(temp_s0, s32 *, 0xC), M2C_FIELD(&D_800596B0, s16 *, 0x38));
                func_8022A3B4(&D_800596B0, M2C_FIELD(temp_s0, s16 *, 0x10), M2C_FIELD(temp_s0, s16 *, 0x12), M2C_FIELD(temp_s0, s32 *, 4), var_s1, (s32) M2C_FIELD(&D_800596B0, s16 *, 0x38));
                var_a2 = M2C_FIELD(&D_800596B0, s16 *, 0x38);
            } else {
                func_8022A7EC(&D_800596B0, M2C_FIELD(temp_s0, s32 *, 0xC), 0);
                func_8022A3B4(&D_800596B0, M2C_FIELD(temp_s0, s16 *, 0x10), M2C_FIELD(temp_s0, s16 *, 0x12), M2C_FIELD(temp_s0, s32 *, 4), var_s1, 0);
                var_a2 = 0;
            }
            func_8022A984(&D_800596B0, M2C_FIELD(temp_s0, s32 *, 0), var_a2);
        }
        temp_s0_2 = M2C_FIELD(&D_800596B0, M2C_UNK **, 0x30);
        if ((temp_s0_2 != NULL) && (M2C_FIELD(&D_800596B0, u16 *, 0x36) & 0x100)) {
            temp_s1 = (u16) M2C_FIELD(&D_800596B0, s16 *, 0x38);
            M2C_FIELD(&D_800596B0, s16 *, 0x38) = (s16) (0xFF - temp_s1);
            temp_v0_2 = M2C_FIELD(temp_s0_2, M2C_UNK (**)(M2C_UNK *), 0x18);
            if (temp_v0_2 != NULL) {
                temp_v0_2(&D_800596B0);
            }
            func_8022A7EC(&D_800596B0, M2C_FIELD(temp_s0_2, s32 *, 0xC), M2C_FIELD(&D_800596B0, s16 *, 0x38));
            func_8022A3B4(&D_800596B0, M2C_FIELD(temp_s0_2, s16 *, 0x10), M2C_FIELD(temp_s0_2, s16 *, 0x12), M2C_FIELD(temp_s0_2, s32 *, 4), M2C_FIELD(temp_s0_2, M2C_UNK **, 8), (s32) M2C_FIELD(&D_800596B0, s16 *, 0x38));
            func_8022A984(&D_800596B0, M2C_FIELD(temp_s0_2, s32 *, 0), M2C_FIELD(&D_800596B0, s16 *, 0x38));
            M2C_FIELD(&D_800596B0, s16 *, 0x38) = (s16) temp_s1;
        }
        var_v0 = func_80229BF8(&D_800596B0);
    }
    return var_v0;
}
