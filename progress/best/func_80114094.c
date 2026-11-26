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

extern u8 D_8004EDEC;
extern M2C_UNK D_8004EDF0;

void func_80114094(u16 *arg0) {
    s32 sp2;
    s32 sp6;
    s32 sp7;
    M2C_UNK sp0;
    u16 sp4;
    M2C_UNK *var_a2;
    s32 var_v1;
    u16 *var_a1;
    u32 temp_v0;
    void *var_a0;

    var_a1 = arg0;
    var_a2 = &D_8004EDF0;
    var_v1 = 0;
    if (D_8004EDEC != 0) {
        var_a0 = arg0 + 3;
        __repair_rows: {
            sp0 = M2C_UNALIGNED32(M2C_FIELD(var_a2, M2C_UNK *, 0));
            sp4 = M2C_UNALIGNED32(M2C_FIELD(var_a2, M2C_UNK *, 4));
            temp_v0 = (u32) (sp2 & 0xC0) >> 4;
            M2C_FIELD(var_a0, s8 *, 1) = (s8) temp_v0;
            if (temp_v0 == 0) {
                *var_a1 = sp4;
                M2C_FIELD(var_a0, u8 *, -1) = sp6;
                M2C_FIELD(var_a0, u8 *, 0) = sp7;
            }
            var_v1 += 1;
            var_a2 += 8;
            var_a0 += 6;
            var_a1 += 6;
        }
if (var_v1 < (s32) D_8004EDEC) goto __repair_rows;
    }
}
