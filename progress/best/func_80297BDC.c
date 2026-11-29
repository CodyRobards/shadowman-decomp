/* machine draft (m2c) for sn-n64-272-0006 -G0 -mips3 -O2 -mgas -meb -mhard-float -fno-strength-reduce, tried by autopilot */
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

void *func_8021E37C(M2C_UNK);                       /* extern */
M2C_UNK func_8021E81C(void *, M2C_UNK, M2C_UNK, M2C_UNK, s32, void *); /* extern */
M2C_UNK func_80239A3C(f32);                         /* extern */
void *func_80296738(M2C_UNK);                       /* extern */
extern void *D_8002C1B0;
extern M2C_UNK D_8002D390;
extern void *D_8005EA2C;
extern M2C_UNK D_8007DB88;

void func_80297BDC(void *arg0) {
    f32 __repair_store_0;
    f32 __repair_store_1;
    
    f32 sp18[3];
    f32 sp28[13];
    f32 temp_f0;
    f32 temp_f3;
    f32 temp_f4;
    f32 temp_f7;
    f32 temp_f8;
    s32 temp_f10;
    s32 temp_t1;
    s32 var_a1;
    s32 var_t0;
    void *temp_v0;
    void *temp_v0_2;
    void *temp_v0_3;
    void *temp_v0_4;
    void *var_v1;

    __repair_store_0 = (f32) (M2C_FIELD(arg0, f32 *, 0x4C) + M2C_FIELD(arg0, f32 *, 0xC));
    __repair_store_1 = (f32) (M2C_FIELD(arg0, f32 *, 0xC) * *(f32 *)0x215940);
    M2C_FIELD(arg0, f32 *, 0x4C) = __repair_store_0;
    M2C_FIELD(arg0, f32 *, 0xC) = __repair_store_1;
    temp_f0 = M2C_FIELD(arg0, f32 *, 0x54) - M2C_FIELD(&D_8007DB88, f32 *, 4);
    M2C_FIELD(arg0, f32 *, 0x54) = temp_f0;
    if (temp_f0 <= 0.0f) {
        M2C_FIELD(arg0, f32 *, 0x54) = 0.0f;
    }
    temp_v0 = func_8021E37C(4);
    if (temp_v0 != NULL) {
        temp_v0_2 = func_80296738(0x15);
        D_8002C1B0 = temp_v0_2;
        if (temp_v0_2 != NULL) {
            func_80239A3C(M2C_FIELD(arg0, f32 *, 0x28));
            temp_f10 = (s32) ((M2C_FIELD(arg0, f32 *, 0x54) / M2C_FIELD(arg0, f32 *, 0x50)) * *(f32 *)0x215944);
            sp28[12] = temp_f10;
            var_t0 = 3; if (temp_f10 != 0) {
                sp28[1] = 0.0f;
                sp28[0] = -M2C_FIELD(arg0, f32 *, 0x4C);
                sp28[2] = -M2C_FIELD(arg0, f32 *, 0x4C);
                sp28[4] = 0.0f;
                sp28[3] = M2C_FIELD(arg0, f32 *, 0x4C);
                sp28[5] = -M2C_FIELD(arg0, f32 *, 0x4C);
                sp28[7] = 0.0f;
                sp28[6] = M2C_FIELD(arg0, f32 *, 0x4C);
                var_v1 = temp_v0 + 0x30;
                sp28[8] = M2C_FIELD(arg0, f32 *, 0x4C);
                var_a1 = 0x24;
                sp28[10] = 0.0f;
                sp28[9] = -M2C_FIELD(arg0, f32 *, 0x4C);
                temp_t1 = temp_f10 - 0x100;
                sp28[11] = M2C_FIELD(arg0, f32 *, 0x4C);
                do {
                    temp_v0_3 = var_a1 + sp18;
                    temp_v0_4 = temp_v0_3 + 0x10;
                    temp_f3 = M2C_FIELD(temp_v0_3, f32 *, 0x10);
                    temp_f8 = M2C_FIELD(temp_v0_4, f32 *, 4);
                    temp_f7 = M2C_FIELD(temp_v0_4, f32 *, 8);
                    temp_f4 = (temp_f3 * M2C_FIELD(&D_8002D390, f32 *, 0)) + (temp_f8 * M2C_FIELD(&D_8002D390, f32 *, 4)) + (temp_f7 * M2C_FIELD(&D_8002D390, f32 *, 8));
                    sp18[0] = temp_f4;
                    M2C_FIELD(sp18, f32 *, 4) = (f32) ((temp_f3 * M2C_FIELD(&D_8002D390, f32 *, 0xC)) + (temp_f8 * M2C_FIELD(&D_8002D390, f32 *, 0x10)) + (temp_f7 * M2C_FIELD(&D_8002D390, f32 *, 0x14)));
                    do { M2C_FIELD(sp18, f32 *, 8) = (f32) ((temp_f3 * M2C_FIELD(&D_8002D390, f32 *, 0x18)) + (temp_f8 * M2C_FIELD(&D_8002D390, f32 *, 0x1C)) + (temp_f7 * M2C_FIELD(&D_8002D390, f32 *, 0x20)));
                    M2C_FIELD(var_v1, s16 *, 0) = (s16) (s32) ((temp_f4 + M2C_FIELD(arg0, f32 *, 0)) - M2C_FIELD(D_8005EA2C, f32 *, 0)); } while (0);
                    M2C_FIELD(var_v1, s16 *, 2) = (s16) (s32) ((sp18[1] + M2C_FIELD(arg0, f32 *, 4)) - M2C_FIELD(D_8005EA2C, f32 *, 4));
                    var_a1 -= 0xC;
                    var_t0 -= 1;
                    M2C_FIELD(var_v1, s16 *, 4) = (s16) (s32) ((sp18[2] + M2C_FIELD(arg0, f32 *, 8)) - M2C_FIELD(D_8005EA2C, f32 *, 8));
                    var_v1 -= 0x10;
                } while (var_t0 != -1);
                M2C_FIELD(temp_v0, s16 *, 6) = 0;
                M2C_FIELD(temp_v0, s16 *, 0xA) = 0;
                M2C_FIELD(temp_v0, s16 *, 8) = 0;
                M2C_FIELD(temp_v0, s32 *, 0xC) = temp_t1;
                M2C_FIELD(temp_v0, s16 *, 0x16) = 0;
                M2C_FIELD(temp_v0, s16 *, 0x1A) = 0;
                M2C_FIELD(temp_v0, s32 *, 0x1C) = temp_t1;
                M2C_FIELD(temp_v0, s16 *, 0x26) = 0;
                do { M2C_FIELD(temp_v0, s16 *, 0x18) = (s16) (M2C_FIELD(D_8002C1B0, u8 *, 4) << 6); } while (0);
                M2C_FIELD(temp_v0, s16 *, 0x28) = (s16) (M2C_FIELD(D_8002C1B0, u8 *, 4) << 6);
                M2C_FIELD(temp_v0, s32 *, 0x2C) = temp_t1;
                M2C_FIELD(temp_v0, s16 *, 0x36) = 0;
                M2C_FIELD(temp_v0, s16 *, 0x38) = 0;
                M2C_FIELD(temp_v0, s16 *, 0x2A) = (s16) (M2C_FIELD(D_8002C1B0, u8 *, 5) << 6);
                M2C_FIELD(temp_v0, s32 *, 0x3C) = temp_t1;
                M2C_FIELD(temp_v0, s16 *, 0x3A) = (s16) (M2C_FIELD(D_8002C1B0, u8 *, 5) << 6);
                if (D_8002C1B0 != NULL) {
                    func_8021E81C(temp_v0, 0, 0, 4, 0, D_8002C1B0);
                }
            }
        }
    }
}
