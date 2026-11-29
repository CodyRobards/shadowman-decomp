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

M2C_UNK func_8026B618(s32, s8);                     /* extern */
M2C_UNK func_8026B718(s32, M2C_UNK);                /* extern */
s8 func_8026B72C(s32);                              /* extern */
s32 func_8026B744(s32);      /* extern */
extern M2C_UNK D_200E6C;
extern M2C_UNK D_8007DB78;

struct __rows___base_D_8007DB78_4 { char pad[0x40]; struct { union { f32 f32; s32 s32; } u0; } e[1]; };
void func_8026AF1C(s32 arg0) {
    M2C_UNK *__base_D_8007DB78;
    f32 temp_fv0;
    f32 temp_fv0f_3;
    s32 temp_a0;
    
    s8 var_a1;
    s32 temp_a1;
    void *temp_a2;
    void *temp_s0;
    void *temp_v1;
    void *temp_v1_2;
    void *temp_v1_3;

    __base_D_8007DB78 = &D_8007DB78;
    temp_a2 = (void *) (((arg0 * 4)) + (s32) __base_D_8007DB78);
    temp_a0 = M2C_FIELD(temp_a2, s32 *, 0x30);
    if (temp_a0 != -1) {
        temp_a1 = M2C_FIELD(((arg0 * 4) + __base_D_8007DB78), u8 *, 0x48);
        temp_s0 = (&D_200E6C)[temp_a0] + (temp_a1 * 0x38);
        M2C_FIELD(temp_a2, f32 *, 0x40) = (f32) (M2C_FIELD(temp_a2, f32 *, 0x40) + (M2C_FIELD(temp_s0, f32 *, 0x2C) * M2C_FIELD(__base_D_8007DB78, f32 *, 0x14)));
        if (M2C_FIELD(temp_s0, u8 *, 0x33) != 0) {
            M2C_FIELD(temp_a2, f32 *, 0x4C) = (f32) (M2C_FIELD(temp_a2, f32 *, 0x4C) + M2C_FIELD(temp_s0, f32 *, 0xC));
        }
        if (M2C_FIELD(temp_s0, u8 *, 0x34) != 0) {
            if (M2C_FIELD(temp_a2, f32 *, 0x4C) > M2C_FIELD(temp_s0, f32 *, 0x10)) {
                M2C_FIELD(temp_a2, f32 *, 0x4C) = M2C_FIELD(temp_s0, f32 *, 0x10);
            }
        }
        if (M2C_FIELD(temp_s0, u8 *, 0x36) != 0) {
            temp_v1 = (void *) (((arg0 * 4)) + (s32) __base_D_8007DB78);
            M2C_FIELD(temp_v1, f32 *, 0x54) = (f32) (M2C_FIELD(temp_v1, f32 *, 0x54) + M2C_FIELD(temp_s0, f32 *, 0x20));
        }
        if (M2C_FIELD(temp_s0, u8 *, 0x37) != 0) {
            temp_v1_2 = (void *) (((arg0 * 4)) + (s32) __base_D_8007DB78);
            if (M2C_FIELD(temp_v1_2, f32 *, 0x54) > M2C_FIELD(temp_s0, f32 *, 0x24)) {
                M2C_FIELD(temp_v1_2, f32 *, 0x54) = M2C_FIELD(temp_s0, f32 *, 0x24);
            }
        }
        temp_v1_3 = (void *) (((arg0 * 4)) + (s32) __base_D_8007DB78);
        if (M2C_FIELD(temp_v1_3, f32 *, 0x54) < 0.0f) {
            M2C_FIELD(temp_v1_3, f32 *, 0x54) = 0.0f;
        }
        if (M2C_FIELD(temp_v1_3, f32 *, 0x4C) < 0.0f) {
            M2C_FIELD(temp_v1_3, f32 *, 0x4C) = 0.0f;
        }
        temp_fv0 = M2C_FIELD(temp_v1_3, f32 *, 0x40);
        temp_fv0f_3 = *(f32 *)0x20E310;
        if (temp_fv0f_3 > temp_fv0) {
            temp_a0 = (s32) temp_fv0;
        } else {
            temp_a0 = (s32) (temp_fv0 - temp_fv0f_3); temp_a0 = temp_a0 | 0x80000000;
        }
        if ((u32) (temp_a0 & 0xFF) >= (u8) M2C_FIELD(temp_s0, u8 *, 0)) {
            if ((M2C_FIELD(temp_s0, u8 *, 0x30) != 1) && (M2C_FIELD(temp_s0, u8 *, 0x31) != 1)) {
                if (func_8026B744(arg0) == -1) {
                    var_a1 = func_8026B72C(arg0);
                } else {
                    goto block_26;
                }
                func_8026B618(arg0, var_a1);
                func_8026B718(arg0, -1);
            } else {
                if (func_8026B744(arg0) != -1) {
block_26:
                    var_a1 = M2C_FIELD((arg0 + __base_D_8007DB78), s8 *, 0x4A);
                    func_8026B618(arg0, var_a1);
                    func_8026B718(arg0, -1);
                }
            }
            if (M2C_FIELD(temp_s0, u8 *, 0x31) == 1) {
                (((struct __rows___base_D_8007DB78_4 *)__base_D_8007DB78)->e[arg0].u0.f32) = (f32) M2C_FIELD(temp_s0, f32 *, 0x28);
                return;
            }
            (((struct __rows___base_D_8007DB78_4 *)__base_D_8007DB78)->e[arg0].u0.s32) = 0;
        }
    }
}
