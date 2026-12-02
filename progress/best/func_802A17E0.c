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

s32 func_80113AD0();
s32 func_8022E848(void *, void *, f32, s32, s32, s32, s32, s32 *); /* extern */
s32 func_80296738();
s32 func_8029B14C(s32, s32, f32, f32, s32);
extern s32 D_8002C1B0;
extern char D_800619F0[];
extern char D_8007DB78[];

typedef struct { f32 __repair_v[3]; } __repair_vec3;
void func_802A17E0(void *arg0) {
    s32 *__base_D_800619F0;
    f32 sp20[3];
    f32 temp_f0;
    f64 var_f4;
    s32 temp_v0;
    
    s32 temp_v1;
    s32 var_a3;
    s32 var_s1;
    s32 var_s3;
    u32 temp_v0_3;
    u32 var_s2;
    void *temp_a0;
    void *temp_s0;
    

    temp_f0 = (*(f32 *)((s8 *)arg0 + 0x54)) - D_8007DB8C;
    temp_s0 = (*(s32 **)((s8 *)arg0 + 0x44));
    (*(f32 *)((s8 *)arg0 + 0x54)) = temp_f0;
    if (temp_f0 <= 0.0f) {
        (*(f32 *)((s8 *)arg0 + 0x54)) = 0.0f;
    }
    (*(f32 *)((s8 *)arg0 + 8)) += ((*(f32 *)((s8 *)arg0 + 0x20)) * D_8007DB8C);
    (*(f32 *)((s8 *)arg0 + 0)) += ((*(f32 *)((s8 *)arg0 + 0x18)) * D_8007DB8C);
    (*(f32 *)((s8 *)arg0 + 4)) += ((*(f32 *)((s8 *)arg0 + 0x1C)) * D_8007DB8C);
    sp20[0] = -(*(f32 *)((s8 *)arg0 + 0x18));
    sp20[1] = -(*(f32 *)((s8 *)arg0 + 0x1C));
    sp20[2] = -(*(f32 *)((s8 *)arg0 + 0x20));
    func_8029B14C(arg0, sp20, 0.8f, 30.0f, 2);
    if (temp_s0 != NULL) {
        temp_v1 = (*(s32 *)((s8 *)temp_s0 + 4));
        (*(s32 *)((s8 *)temp_s0 + 4)) = (s32) (temp_v1 - 1);
        if (temp_v1 == 0) {
            (*(s32 *)((s8 *)temp_s0 + 4)) = 0xB;
        }
        temp_a0 = temp_s0 + ((*(s32 *)((s8 *)temp_s0 + 4)) * 0xC);
        (*(__repair_vec3 *) ((s8 *) (temp_a0) + 8)) = (*(__repair_vec3 *) ((s8 *) (arg0) + 0));
        temp_v0_3 = (*(u32 *)((s8 *)temp_s0 + 0)) + 1;
        (*(u32 *)((s8 *)temp_s0 + 0)) = temp_v0_3;
        if (temp_v0_3 >= 0xDU) {
            (*(u32 *)((s8 *)temp_s0 + 0)) = 0xCU;
        }
        temp_v1 = func_80296738(0x26);
        D_8002C1B0 = temp_v1;
        if (temp_v1 != 0) {
            var_s3 = (*(s32 *)((s8 *)temp_s0 + 4));
            var_s2 = 0;
            if (((*(u32 *)((s8 *)temp_s0 + 0)) - 1) > var_s2) {
                
                s32 k0x30 = 0x30;
                var_s1 = (var_s3 * 0xC) + 8;
                do {
                    var_a3 = 0;
                    if (var_s2 != 0) {
                        var_a3 = 3;
                        if (var_s2 != ((*(u32 *)((s8 *)temp_s0 + 0)) - 1)) {
                            var_a3 = (func_80113AD0() % 2) + 1;
                        }
                    }
                    temp_a0 = temp_s0 + var_s1;
                    var_s3 += 1;
                    var_s1 += 0xC;
                    if (var_s3 == 0xC) {
                        var_s1 = 8;
                        var_s3 = 0;
                    }
                    temp_v1 = k0x30 - ((var_s2 * 0x30) / (u32) (*(u32 *)((s8 *)temp_s0 + 0)));
                    var_f4 = (f64) temp_v1;
                    if (temp_v1 < 0) {
                        var_f4 += *(f64 *)0x215F90;
                    }
                    __base_D_800619F0 = D_800619F0;
                    func_8022E848(temp_a0, temp_s0 + var_s1, (f32) var_f4, var_a3, 0xFF, 0x46, 0, __base_D_800619F0);
                    var_s2 += 1;
                    
                } while (var_s2 < (u32) ((*(u32 *)((s8 *)temp_s0 + 0)) - 1));
            }
        }
    }
}
