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

s32 func_801073A0();
s32 func_801073F4();
s32 func_801074D8();
s32 func_801079E0();
extern char D_8004B420[];
extern char D_80080000[];

struct __rows_D_8004B420_4 { char pad[0x1580]; struct { char p0[0x2]; u8 m2; u8 m3; } e[1]; };
void func_80107554(s16 arg0, s32 *arg1, s32 arg2, u8 *arg3) {
    s32 *temp_s3;
    s32 *var_a1;
    s32 var_a3;
    u8 *var_s0;
    u8 temp_v1_3;
    
    short var_s2;
    void *temp_a1;
    void *temp_v1;
    void *temp_v1_2;
    void *var_a0;
    void *var_a1_2;
    void *var_a2;
void *__repair_phase_var_a2;
    
    void *var_s1;
  s32 __repair_narrow_var_s2;

    var_a1 = arg1;
    temp_s3 = var_a1;
    var_s0 = arg3;
    if (arg0 & 1) {
        var_s0 = arg3 - 1;
    }
    if ((M2C_FIELD(var_s0, u8 *, 0) != 0xFF) && (var_a1 = D_8004B420, temp_v1 = (M2C_FIELD(var_s0, u8 *, 0) * 0x10) + D_8004B420, (M2C_FIELD(temp_v1, u8 *, 0x933) != 0xFF))) {
        var_s2 = M2C_FIELD(temp_v1, u8 *, 0x933);
        (((struct __rows_D_8004B420_4 *)D_8004B420)->e[var_s2].m3) = (u8) M2C_FIELD(temp_s3, u8 *, 0xA);
    } else if ((M2C_FIELD(var_s0, u8 *, 1) != 0xFF) && (var_a1 = D_8004B420, temp_v1_2 = (M2C_FIELD(var_s0, u8 *, 1) * 0x10) + D_8004B420, (M2C_FIELD(temp_v1_2, u8 *, 0x933) != 0xFF))) {
        var_s2 = M2C_FIELD(temp_v1_2, u8 *, 0x933);
        (((struct __rows_D_8004B420_4 *)D_8004B420)->e[var_s2].m2) = (u8) M2C_FIELD(temp_s3, u8 *, 0xA);
    } else {
        var_s2 = func_801074D8(0xFF, var_a1);
        if (arg0 & 1) {
            var_a2 = ((s32) (var_s2 << 0x10) >> 0xE) + D_8004B420;
            M2C_FIELD(var_a2, u8 *, 0x1583) = (u8) M2C_FIELD(temp_s3, u8 *, 0xA);
            temp_v1_3 = M2C_FIELD(var_s0, u8 *, 0);
            var_s1 = D_8004B420 + 0x1378;
            var_a0 = var_s1; if (temp_v1_3 != 0xFF) {
void *var_s0_2;

                var_s0_2 = (void *)((temp_v1_3 * 0x10)); var_s0_2 = (void *)((char *)var_s0_2 + (s32)((D_8004B420 + 0x928)));
                var_a1_2 = var_s0_2;
                M2C_FIELD(var_a2, u8 *, 0x1582) = (u8) M2C_FIELD(var_s0_2, u8 *, 0xA);
                M2C_FIELD(var_s0_2, u8 *, 0xB) = var_s2;
                func_801073A0(var_a0, var_a1_2, var_a2);
                do { func_801073F4(var_s1, var_s0_2); } while (0);
            }
        } else {
            __repair_phase_var_a2 = ((s32) (var_s2 << 0x10) >> 0xE) + D_8004B420;
            M2C_FIELD(__repair_phase_var_a2, u8 *, 0x1582) = (u8) M2C_FIELD(temp_s3, u8 *, 0xA);
            temp_v1_3 = M2C_FIELD(var_s0, u8 *, 1);
            var_s1 = D_8004B420 + 0x1378;
            if (temp_v1_3 != 0xFF) {
void *var_s0_2;

                var_a0 = var_s1;
                var_s0_2 = (temp_v1_3 * 0x10) + (D_8004B420 + 0x928);
                var_a1_2 = var_s0_2;
                M2C_FIELD(__repair_phase_var_a2, u8 *, 0x1583) = (u8) M2C_FIELD(var_s0_2, u8 *, 0xA);
                M2C_FIELD(var_s0_2, u8 *, 0xB) = var_s2;
                func_801073A0(var_a0, var_a1_2, __repair_phase_var_a2);
                do { func_801073F4(var_s1, var_s0_2); } while (0);
            }
        }
        M2C_FIELD((((s32) (var_s2 << 0x10) >> 0xE) + D_8004B420), s16 *, 0x1580) = (s16) (arg0 & 0xFFFE);
    }
    M2C_FIELD(temp_s3, s16 *, 8) = arg0;
    M2C_FIELD(temp_s3, u8 *, 0xB) = var_s2;
    *arg3 = M2C_FIELD(temp_s3, u8 *, 0xA);
    __repair_narrow_var_s2 = (s16) var_s2;
    { u8 *bp = D_8004B420; temp_a1 = bp + __repair_narrow_var_s2 * 4; }
    if (M2C_FIELD(temp_a1, u8 *, 0x1582) != 0xFF) {
        var_a3 = ((s32) &D_80080000 & 0x03FFFFFF) + (M2C_FIELD(temp_a1, u8 *, 0x1582) << 0xC);
    } else {
        var_a3 = -1;
    }
    if (M2C_FIELD((((s32) (var_s2 << 0x10) >> 0xE) + D_8004B420), u8 *, 0x1583) != 0xFF) {

    }
    func_801079E0(__repair_narrow_var_s2, 0, M2C_FIELD(temp_a1, u16 *, 0x1580) << 0xC, var_a3, 7);
}
