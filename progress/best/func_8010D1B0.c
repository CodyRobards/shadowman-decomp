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

M2C_UNK func_8010B470(f32);                         /* extern */
M2C_UNK func_80234B70(f32 *);                       /* extern */
extern void *D_8006A4FC;

s32 func_8010D1B0(void *arg0, f32 arg1) {
    f32 sp10;
    s32 sp14;
    f32 sp18;
    f32 temp_fv0;
    f32 temp_fv0_2;
    f32 temp_fv1;
    f32 var_fa0;

    temp_fv0 = M2C_FIELD(arg0, f32 *, 0x30) - M2C_FIELD(D_8006A4FC, f32 *, 0x24);
    sp14 = 0;
    sp10 = temp_fv0;
    temp_fv0_2 = M2C_FIELD(arg0, f32 *, 0x38) - M2C_FIELD(D_8006A4FC, f32 *, 0x2C);
    sp18 = temp_fv0_2;
    if (((temp_fv0 * temp_fv0) + (temp_fv0_2 * temp_fv0_2)) < arg1) {
        return 1;
    }
    func_80234B70(&sp10);
    temp_fv1 = (M2C_FIELD(arg0, f32 *, 0x10) * sp10) + (M2C_FIELD(arg0, f32 *, 0x18) * sp18);
    var_fa0 = *(f32 *)0x102000;
    if (!(*(f32 *)0x101FFC < temp_fv1)) {
        if (temp_fv1 < *(f32 *)0x102004) {
            var_fa0 = -var_fa0;
            goto block_5;
        }
    } else {
block_5:
        func_8010B470(var_fa0);
    }
    return 0;
}
