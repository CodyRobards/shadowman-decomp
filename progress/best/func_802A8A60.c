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
extern float D_8007DB8C;
/* machine draft (m2c) for sn-n64-281 -G0 -mips3 -O2 -mgas -meb -mcpu=VR4300 -mhard-float -mfp64, tried by autopilot */

s32 func_80109A1C();
s32 func_80113AD0();
f32 func_8022EBE8(f32);                             /* extern */
f32 func_8022EC3C(f32, f32 *);                      /* extern */
s32 func_8029B14C();
s32 func_802A6448();
s32 func_802A6508();
s32 func_802A6808();
extern char D_8007DB88[];

void func_802A8A60(void *arg0) {
    struct {
        f32 f28;
        s32 f2C;
        f32 f30;
    } __repair_frame;
    f32 sp18[3];
    f32 *var_a0;
    f32 *var_a0_2;
    f32 *var_v0;
    f32 temp_fs0;
    f32 temp_fs0_2;
    f32 temp_fs0_3;
    f32 temp_fv0;
    s32 temp_a0;
    s32 temp_ret;
    u32 var_s0;
    u32 var_s0_2;
    u32 var_s0_3;
    float temp;

    func_802A6808();
    if (!(M2C_FIELD(arg0, u8 *, 0x50) & 4)) {
        if (M2C_FIELD(((M2C_FIELD(arg0, s32 *, 0x44) * 0x50) + M2C_FIELD(M2C_FIELD(arg0, s32 **, 8), s32 *, 8)), u8 *, 0x33) & 1) {
            M2C_FIELD(arg0, f32 *, 0x70) -= (D_8007DB8C * *(f32 *)0x2163A0);
        }
    }
    var_v0 = D_8007DB88 + 4;
    temp_fv0 = M2C_FIELD(arg0, f32 *, 0x30) - *var_v0;
    M2C_FIELD(arg0, f32 *, 0x30) = temp_fv0;
    if (temp_fv0 <= 0.0f) {
        M2C_FIELD(arg0, f32 *, 0x30) = 0.0f;
    }
    var_s0 = 0;
    if (!(M2C_FIELD(arg0, u8 *, 0x50) & 4)) {
        var_a0 = arg0 + 0x54;
        __repair_rows: {
            func_8029B14C(var_a0, arg0 + 0x6C, 0x3E4CCCCD, 0x41700000, 2);
            var_s0 += 1;
            var_a0 = arg0 + 0x54;
        }
if (var_s0 < 3U) goto __repair_rows;
        var_s0_2 = 0;
        if (*(f32 *)0x2163A8 < func_8022EC3C(*(f32 *)0x2163A4, var_a0)) {
            var_a0_2 = arg0 + 0x54;
            __repair_rows_: {
                var_s0_2 += 1;
                func_8029B14C(var_a0_2, arg0 + 0x6C, 0x3E4CCCCD, 0x42700000, 2);
                var_a0_2 = arg0 + 0x54;
            }
if (var_s0_2 < 3U) goto __repair_rows_;
        }
    } else {
        temp_fs0 = *(f32 *)0x2163AC;
        do {
            sp18[0] = func_8022EBE8(temp_fs0);
            sp18[1] = func_8022EBE8(temp_fs0);
            var_s0 += 1;
            sp18[2] = func_8022EBE8(temp_fs0);
            func_8029B14C(arg0 + 0x54, sp18, 0x3F666666, 0x41700000, 2);
        } while (var_s0 < 3U);
        temp_ret = func_80113AD0();
        if ((temp_ret % 10) >= 8) {
            temp = 0.0f;
            sp18[2] = temp;
            sp18[0] = temp;
            temp_fs0_2 = *(f32 *)0x2163B8;
            sp18[1] = func_8022EC3C(*(f32 *)0x2163B0, (f32 *) (temp_ret / 10)) + *(f32 *)0x2163B4;
            __repair_frame.f28 = M2C_FIELD(arg0, f32 *, 0x54);
            __repair_frame.f2C = M2C_FIELD(arg0, s32 *, 0x58);
            __repair_frame.f30 = M2C_FIELD(arg0, f32 *, 0x5C);
            __repair_frame.f28 += func_8022EBE8(temp_fs0_2);
            __repair_frame.f30 += func_8022EBE8(temp_fs0_2);
            func_8029B14C(&__repair_frame, sp18, 0x3F666666, 0x41700000, 2);
        }
    }
    var_s0_3 = 0;
    if (M2C_FIELD(arg0, f32 *, 0x30) <= 0.0f) {
        temp_fs0_3 = *(f32 *)0x2163BC;
        do {
            sp18[0] = func_8022EBE8(temp_fs0_3);
            sp18[1] = func_8022EBE8(temp_fs0_3);
            var_s0_3 += 1;
            sp18[2] = func_8022EBE8(temp_fs0_3);
            func_8029B14C(arg0 + 0x54, sp18, 0x3F70A3D7, 0x420C0000, 2);
        } while (var_s0_3 < 0x10U);
        temp_a0 = M2C_FIELD(arg0, s32 *, 0x1C);
        if (temp_a0 != 0) {
            func_80109A1C(temp_a0);
        }
        func_802A6508(arg0, 0xD);
        func_802A6448(arg0);
    }
}
