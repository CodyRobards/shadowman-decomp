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

M2C_UNK func_80116EB0(); /* extern */
s32 func_80118570(s32);                             /* extern */
extern M2C_UNK D_80058EF0;
extern M2C_UNK D_8005901C;
extern M2C_UNK D_80059086;

void func_80221EF0(void) {
    s32 temp_a0;
    s32 temp_v0;
    s32 var_a2;
    s8 temp_a0_2;
    s8 temp_a0_3;
    u16 var_v1;
    void *var_a1;
    void *var_s0;

    temp_a0 = func_80118570(1);
    M2C_FIELD(&D_80059086, M2C_UNK *, 0) = M2C_UNALIGNED32(M2C_FIELD(&D_80059086, M2C_UNK *, -0x162));
    M2C_FIELD(&D_80059086, M2C_UNK *, 4) = M2C_UNALIGNED32(M2C_FIELD(&D_80059086, M2C_UNK *, -0x15E));
    M2C_FIELD(&D_80059086, M2C_UNK *, 8) = M2C_UNALIGNED32(M2C_FIELD(&D_80059086, M2C_UNK *, -0x15A));
    M2C_FIELD(&D_80059086, M2C_UNK *, 0xC) = M2C_UNALIGNED32(M2C_FIELD(&D_80059086, M2C_UNK *, -0x156));
    M2C_FIELD(&D_80059086, M2C_UNK *, 0x10) = M2C_UNALIGNED32(M2C_FIELD(&D_80059086, M2C_UNK *, -0x152));
    M2C_FIELD(&D_80059086, M2C_UNK *, 0x14) = M2C_UNALIGNED32(M2C_FIELD(&D_80059086, M2C_UNK *, -0x14E));
    M2C_FIELD(&D_80059086, M2C_UNK *, 0x18) = M2C_UNALIGNED32(M2C_FIELD(&D_80059086, M2C_UNK *, -0x14A));
    M2C_FIELD(&D_80059086, M2C_UNK *, 0x1C) = M2C_UNALIGNED32(M2C_FIELD(&D_80059086, M2C_UNK *, -0x146));
    M2C_FIELD(&D_80059086, M2C_UNK *, 0x20) = M2C_UNALIGNED32(M2C_FIELD(&D_80059086, M2C_UNK *, -0x142));
    M2C_FIELD(&D_80059086, M2C_UNK *, 0x24) = M2C_UNALIGNED32(M2C_FIELD(&D_80059086, M2C_UNK *, -0x13E));
    var_s0 = &D_80059086 - 0x17E;
    func_80118570(temp_a0);
    var_a2 = 0;
    var_a1 = var_s0;
    __repair_rows: {
        temp_a0_2 = M2C_FIELD(var_s0, s8 *, 0x190);
        var_v1 = M2C_FIELD(var_s0, u16 *, 0x18E);
        if (temp_a0_2 >= 0x1F) {
            var_v1 |= 0x20000;
        } else if (temp_a0_2 < -0x1E) {
            var_v1 |= 0x10000;
        }
        temp_a0_3 = M2C_FIELD(var_s0, s8 *, 0x191);
        if (temp_a0_3 >= 0x1F) {
            var_v1 |= 0x40000;
        } else if (temp_a0_3 < -0x1E) {
            var_v1 |= 0x80000;
        }
        var_s0 += 6;
        temp_v0 = M2C_FIELD(var_a1, s32 *, 0x1A8);
        var_a2 += 1;
        M2C_FIELD(var_a1, s32 *, 0x1A8) = (s32) var_v1;
        M2C_FIELD(var_a1, s32 *, 0x1B8) = (s32) (var_v1 & ~temp_v0);
        var_a1 += 4;
    }
if (var_a2 < 4) goto __repair_rows;
    func_80116EB0(&D_8005901C, &D_80058EF0, 1, 0x80000);
    func_80116EB0(&D_8005901C, &D_80058EF0 + 0xC, 1);
}
