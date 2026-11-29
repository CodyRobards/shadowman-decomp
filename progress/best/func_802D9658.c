/* machine draft (m2c) for sn-n64-281 -G0 -mips3 -O2 -mgas -meb -mcpu=VR4300 -mhard-float -mfp64, tried by autopilot */
#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))
#define M2C_BITS_F32(expr) (m2c_bits = (u32)(expr), *(f32 *)&m2c_bits)
extern u32 m2c_bits;
#define M2C_PTR_FROM_F32(type, expr) ((type)(m2c_fbits = (expr), *(u32 *)&m2c_fbits))
extern f32 m2c_fbits;
#define M2C_ERROR(desc) (0)
#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif

/* the jump table's data is not in the project: the switch below is cut where its jump was and its cases are not drafted (import the table's bytes, e.g. memory_regions.json for an overlay, and regenerate) */
M2C_UNK func_80116D80(M2C_UNK *, s32 *, M2C_UNK);   /* extern */
M2C_UNK func_80116EB0(M2C_UNK *, M2C_UNK *, M2C_UNK); /* extern */
M2C_UNK *func_802295C0(s32, s32);                   /* extern */
u32 func_802D9EC4(s32);                             /* extern */
extern M2C_UNK D_80046380;
extern s8 D_8004638C;
extern M2C_UNK D_8005901C;
extern M2C_UNK D_8007DC10;
extern M2C_UNK D_8007DC30;
extern s32 D_8007E038;
extern s32 D_8007E03C;
extern s32 D_8007E048;
extern s32 D_8007E050;
extern M2C_UNK jtbl_2D6DD8;

M2C_UNK *func_802D9658(s32 arg0) {
    s32 sp10;
    M2C_UNK *var_v0;
M2C_UNK *__repair_phase_var_v0;
    s32 var_a1;
    u32 temp_a0;
    
    u32 temp_v1;
    u32 temp;

    M2C_FIELD(&D_8007DC10, s32 *, 0) = 0;
    M2C_FIELD(&D_8007DC10, s8 *, 4) = 0;
    func_80116EB0(&D_8005901C, &D_80046380, 1);
    do { func_80116D80(&D_8007DC30, &sp10, 1); } while (0);
    temp_a0 = func_802D9EC4(sp10);
    if (temp_a0 != 2) {
        if (temp_a0 < 3U) {
            if (temp_a0 == 0) {
            goto block_7;
        }
            else {
                goto block_9;
            }}
        if (temp_a0 != 3) {
            if (temp_a0 != 7) {
block_9:
                M2C_FIELD(&D_8007DC10, s32 *, 0) = 3;
                func_80116EB0(&D_8005901C, &D_80046380, 1);
                do { do { do { func_80116D80(&D_8007DC30, &sp10, 1); } while (0); } while (0); } while (0);
                do { do { do { temp_a0 = func_802D9EC4(sp10); } while (0); } while (0); } while (0);
                D_8004638C = 1;
                if (temp_a0 == 0) {
                    var_a1 = D_8007E048;
                    goto block_17;
                }
                do { temp = temp_a0 - 2; } while (0);
                temp_v1 = temp;
                var_v0 = &jtbl_2D6DD8;
                if (temp_v1 < 6U) {
                    return *(s32 *)((temp_v1 * 4) + &jtbl_2D6DD8);
                }
                /* Duplicate return node #18. Try simplifying control flow for better match */
                return var_v0;
            }
            var_a1 = D_8007E038;
            goto block_17;
        }
block_7:
        var_a1 = D_8007E050;
        goto block_17;
    }
    var_a1 = D_8007E03C;
block_17:
    __repair_phase_var_v0 = func_802295C0(arg0, var_a1);
    return __repair_phase_var_v0;
}
