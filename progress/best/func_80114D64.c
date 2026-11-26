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

s32 func_80114F90();
s32 func_80115528();
s32 func_80115764();
s32 func_801157D0();
s32 func_80115800();
s32 func_80116D80();
u32 func_802DCE50();
extern s8 D_8004EE30;
extern char D_8007E680[];

u32 func_80114D64(s32 arg0, s32 arg1, s32 arg2, u8 *arg3, s16 arg4, s16 arg5, s32 arg6, s32 arg7, s32 arg8, s32 arg9, s32 arg10, s32 arg11, s32 arg12, s16 arg13) {
    s32 *var_a1;
    s32 *var_s1;
    char *var_v1_2;
    s32 var_s3;
    s32 var_v1;
    s32 var_v1_3;
    u32 var_s0;
    char *var_s2;
    u8 temp_v0_3;
    void *temp_v0;
    void *temp_v0_2;

    var_s2 = arg3;
    var_s3 = 2;
    func_80115764();
    D_8004EE30 = 2;
    func_80114F90(arg1, arg2 & 0xFFFF);
    func_80115800(1, D_8007E680);
    func_80116D80(arg0, 0, 1);
loop_1:
    func_80115800(0, D_8007E680);
    func_80116D80(arg0, 0, 1);
    var_s1 = D_8007E680;
    if (arg1 != 0) {
        var_v1 = 0;
        if (arg1 > 0) {
            do {
                var_v1 += 1;
                var_s1 += 1;
            } while (var_v1 < arg1);
        }
    }
    var_a1 = var_s1;
    var_v1_2 = &arg4;
    if ((s32) var_a1 & 3) {
        temp_v0 = var_a1 + 0x20;
        do {
            M2C_FIELD(var_v1_2, s32 *, 0) = M2C_UNALIGNED32(M2C_FIELD(var_a1, s32 *, 0));
            M2C_FIELD(var_v1_2, s32 *, 4) = M2C_UNALIGNED32(M2C_FIELD(var_a1, s32 *, 4));
            M2C_FIELD(var_v1_2, s32 *, 8) = M2C_UNALIGNED32(M2C_FIELD(var_a1, s32 *, 8));
            M2C_FIELD(var_v1_2, s32 *, 0xC) = M2C_UNALIGNED32(M2C_FIELD(var_a1, s32 *, 0xC));
            var_a1 += 0x10;
            var_v1_2 += 0x10;
        } while (var_a1 != temp_v0);
    } else {
        temp_v0_2 = var_a1 + 0x20;
        do {
            M2C_FIELD(var_v1_2, s32 *, 0) = (s32) M2C_FIELD(var_a1, s32 *, 0);
            M2C_FIELD(var_v1_2, s32 *, 4) = (s32) M2C_FIELD(var_a1, s32 *, 4);
            M2C_FIELD(var_v1_2, s32 *, 8) = (s32) M2C_FIELD(var_a1, s32 *, 8);
            M2C_FIELD(var_v1_2, s32 *, 0xC) = (s32) M2C_FIELD(var_a1, s32 *, 0xC);
            var_a1 += 0x10;
            var_v1_2 += 0x10;
        } while (var_a1 != temp_v0_2);
    }
    M2C_FIELD(var_v1_2, s32 *, 0) = M2C_UNALIGNED32(M2C_FIELD(var_a1, s32 *, 0));
    M2C_FIELD(var_v1_2, s32 *, 4) = M2C_UNALIGNED32(M2C_FIELD(var_a1, s32 *, 4));
    var_s0 = (u32) ((u8) arg4 & 0xC0) >> 4;
    if (var_s0 != 0) {
        var_s0 = 1;
        goto block_19;
    }
    if ((func_80115528(&arg5, var_a1) & 0xFF) != (u8) arg13) {
        var_s0 = func_802DCE50(arg0, arg1);
        if (var_s0 == 0) {
            var_s0 = 4;
block_19:
            goto block_20;
        }
    } else {
        var_v1_3 = 0;
        do {
            temp_v0_3 = M2C_FIELD((&arg4 + var_v1_3), u8 *, 6);
            var_v1_3 += 1;
            *(u8 *)var_s2 = temp_v0_3;
            var_s2 += 1;
        } while (var_v1_3 < 0x20);
block_20:
        if (var_s0 == 4) {
            var_s3 -= 1;
            if (var_s3 >= 0) {
                goto loop_1;
            }
        }
    }
    func_801157D0();
    return var_s0;
}
