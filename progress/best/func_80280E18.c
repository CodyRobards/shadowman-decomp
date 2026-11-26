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

s32 func_80113AD0();                                /* extern */
M2C_UNK func_80270090(M2C_UNK);                     /* extern */
M2C_UNK func_8027206C();       /* extern */
f32 func_80272260();                                /* extern */
M2C_UNK func_80280FB4(M2C_UNK);                     /* extern */
extern M2C_UNK D_80075568;
extern void *D_8007AFF8;

void func_80280E18(void) {
    M2C_UNK var_a0;
    f32 temp_fv1;
    f32 var_fv0;
    s32 temp_hi;
    s32 temp_ret;
    u32 temp_s0;

    temp_fv1 = func_80272260();
    var_fv0 = *(f32 *)0x214AC8;
    M2C_FIELD(D_8007AFF8, f32 *, 0x70) = (f32) M2C_FIELD(&D_80075568, f32 *, 0x24);
    M2C_FIELD(D_8007AFF8, f32 *, 0x74) = (f32) M2C_FIELD(&D_80075568, f32 *, 0x28);
    M2C_FIELD(D_8007AFF8, f32 *, 0x78) = (f32) M2C_FIELD(&D_80075568, f32 *, 0x2C);
    if (var_fv0 < temp_fv1) {
        if (temp_fv1 < *(f32 *)0x214ACC) {
            temp_ret = func_80113AD0();
            temp_hi = MULT_HI(temp_ret, 0x51EB851F);
            temp_s0 = temp_ret % 100;
            if (temp_s0 < 0x32U) {
                func_8027206C(0xB, 0x1E, temp_hi);
                if (temp_s0 < 0x19U) {
                    func_8027206C(0xD, 0x1E);
                }
                func_80270090(0x15);
                return;
            }
            func_8027206C(6, 0x1E, temp_hi);
            if (temp_s0 < 0x4BU) {
                func_8027206C(7, 0x1E);
                func_80280FB4(0x17);
            }
            goto block_12;
        }
        var_fv0 = *(f32 *)0x214AD0;
        goto block_9;
    }
block_9:
    var_a0 = 7;
    if (temp_fv1 < var_fv0) {
        var_a0 = 6;
    }
    func_8027206C(var_a0, 0x1E);
block_12:
    func_80280FB4(0x17);
}
