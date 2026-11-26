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

extern s32 D_8005E9D0;
extern u32 D_8005E9E8;
extern void *D_8005E9F0;
extern u32 D_8005EA00;
extern s32 D_8005EA04;
extern s32 D_800619D0;
extern void *D_80061A10;
extern u8 D_8007DB7D;

void func_80233B0C(s16 arg0) {
    s16 var_t4;
    s32 temp_s0;
    s32 var_a1;
    s32 var_t3;
    char *var_a0;
    u16 temp_a0;
    u16 temp_v1_2;
    u16 temp_v1_3;
    u16 var_t0;
    u16 var_t1;
    u8 temp_v1;
    void *temp_t2;
    void *var_a2;

    var_t4 = 0;
    if (arg0 < 0) {
        temp_t2 = M2C_FIELD(D_8005E9F0, s32 *, 8) + (~arg0 * 0x28);
        if (D_8005EA04 == -1) {
            D_8005EA04 = (s32) M2C_FIELD(temp_t2, u16 *, 0);
        }
        var_t1 = 0x186A0;
        var_t3 = 0;
        var_t0 = 0;
        D_8005E9D0 += M2C_FIELD(temp_t2, u16 *, 2);
        temp_a0 = M2C_FIELD(temp_t2, u16 *, 2);
        var_a2 = M2C_FIELD(D_80061A10, s32 *, 0x14) + (M2C_FIELD(temp_t2, u16 *, 0) * 0x12);
        if (temp_a0 != 0) {
            do {
                var_a1 = 0;
                temp_v1 = M2C_FIELD(var_a2, u8 *, 0);
                var_a0 = M2C_FIELD(D_80061A10, s32 *, 0x20) + (M2C_FIELD(var_a2, u16 *, 6) * 6);
                if (temp_v1 != 0) {
                    do {
                        temp_v1_2 = *(u16 *)var_a0;
                        if (temp_v1_2 < var_t1) {
                            var_t1 = temp_v1_2;
                        }
                        if (var_t0 < temp_v1_2) {
                            var_t0 = temp_v1_2;
                        }
                        var_a1 += 1;
                        var_a0 += 6;
                    } while (var_a1 < (s32) temp_v1);
                }
                var_t3 += 1;
                var_t4 += M2C_FIELD(var_a2, u8 *, 0);
                var_a2 += 0x12;
            } while (var_t3 < (s32) temp_a0);
        }
        M2C_FIELD(temp_t2, u16 *, 4) = var_t1;
        M2C_FIELD(temp_t2, u16 *, 6) = (u16) ((var_t0 - var_t1) + 1);
        M2C_FIELD(temp_t2, s16 *, 8) = var_t4;
        if (var_t1 < (u32) D_8005EA00) {
            D_8005EA00 = (u32) var_t1;
        }
        if ((u32) D_8005E9E8 < var_t0) {
            D_8005E9E8 = (u32) var_t0;
        }
        temp_v1_3 = M2C_FIELD(temp_t2, u16 *, 6);
        if (D_800619D0 < (s32) temp_v1_3) {
            if (D_8007DB7D == 0) {
                D_800619D0 = (s32) temp_v1_3;
            }
        }
    } else {
        temp_s0 = arg0 * 0x22;
        func_80233B0C(M2C_FIELD((temp_s0 + M2C_FIELD(D_8005E9F0, s32 *, 4)), s16 *, 2));
        func_80233B0C(M2C_FIELD((temp_s0 + M2C_FIELD(D_8005E9F0, s32 *, 4)), s16 *, 4));
    }
}
