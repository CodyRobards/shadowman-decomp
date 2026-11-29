/* machine draft (m2c) for sn-n64-281 -G0 -mips3 -O2 -mgas -meb -mcpu=VR4300 -mhard-float -mfp64, tried by autopilot */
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

f32 func_80113BE0(f32);                        /* extern */
f64 func_8011BDB0(f64);                        /* extern */
M2C_UNK func_8023B630(void *, void *, void *);      /* extern */
M2C_UNK func_8023B714(void *, void *, void *);      /* extern */
M2C_UNK func_8029F170(s32 *, f32, M2C_UNK, M2C_UNK, s32); /* extern */
extern M2C_UNK D_8002DC50;
extern s32 D_8002DC58;
extern s32 D_80052768;
extern s32 D_80074BB0;
extern s32 D_80074BF4;

typedef struct { int field_0; float field_4; float field_8; float field_C; } __repair_record_temp_s1;
void func_8024A1C0(void *arg0) {
    struct {
        s32 f18;
        f32 f1C;
        s32 f20;
    } __repair_frame;
    f64 temp_f20;
    s32 *var_v0;
    s32 *var_v0_entry;
    s32 temp_hi;
    s32 temp_hi_2;
    s32 temp_hi_3;
    void *temp_s0;
    void *temp_s1;

    temp_s0 = M2C_FIELD(arg0, M2C_UNK **, 8);
    temp_s1 = M2C_FIELD(temp_s0, M2C_UNK **, 0x6C);
    var_v0_entry = &D_80074BF4;
    if (D_80074BF4 & 1) {
        if (((__repair_record_temp_s1*)temp_s1)->field_0 == 0) {
            do { do { ((__repair_record_temp_s1*)temp_s1)->field_4 = (f32) M2C_FIELD(temp_s0, f32 *, 0x18);
            ((__repair_record_temp_s1*)temp_s1)->field_8 = (f32) M2C_FIELD(temp_s0, f32 *, 0x1C); } while (0); } while (0);
            ((__repair_record_temp_s1*)temp_s1)->field_0 = 1;
            ((__repair_record_temp_s1*)temp_s1)->field_C = (f32) M2C_FIELD(temp_s0, f32 *, 0x20);
            if (D_80074BB0 != 0xE) {
                M2C_FIELD(temp_s0, u16 *, 0x7E) = (u16) (M2C_FIELD(temp_s0, u16 *, 0x7E) | 0x800);
                goto block_4;
            }
            goto block_8;
        }
block_4:
        if (D_80074BB0 != 0xE) {
            if (M2C_FIELD(temp_s0, s8 *, 0x71) != 0x14) {
                temp_hi = (s32) (D_80052768 + M2C_FIELD(temp_s0, s16 *, 0x7A)) % (s32) D_8002DC58;
                M2C_FIELD(temp_s0, f32 *, 0x18) = (f32) (((__repair_record_temp_s1*)temp_s1)->field_4 + (func_80113BE0(((f32) temp_hi / (f32) D_8002DC58) * *(f32 *)0x202E00) * M2C_FIELD(&D_8002DC50, f32 *, 4)));
                func_8023B630(temp_s0 + 0x18, temp_s0 + 0x34, temp_s0 + 0x24);
                var_v0 = (s32 *)0x80070000;
            } else {
                temp_hi_2 = (s32) (D_80052768 + M2C_FIELD(temp_s0, s16 *, 0x7A)) % (s32) D_8002DC58;
                M2C_FIELD(temp_s0, f32 *, 0x20) = (f32) (((__repair_record_temp_s1*)temp_s1)->field_C + (func_80113BE0(((f32) temp_hi_2 / (f32) D_8002DC58) * *(f32 *)0x202E04) * M2C_FIELD(&D_8002DC50, f32 *, 4)));
                func_8023B714(temp_s0 + 0x18, temp_s0 + 0x34, temp_s0 + 0x24);
                var_v0 = (s32 *)0x80070000;
            }
        } else {
block_8:
            temp_hi_3 = (s32) (D_80052768 + M2C_FIELD(temp_s0, s16 *, 0x7A)) % (s32) D_8002DC58;
            temp_f20 = (f64) ((__repair_record_temp_s1*)temp_s1)->field_C;
            M2C_FIELD(temp_s0, f32 *, 0x20) = (f32) (temp_f20 + (func_8011BDB0((f64) (((f32) temp_hi_3 / (f32) D_8002DC58) * *(f32 *)0x202E08)) * (f64) M2C_FIELD(&D_8002DC50, f32 *, 4)));
            var_v0 = &D_80074BF4;
        }
    }
    if (*var_v0 & 2) {
        __repair_frame.f18 = M2C_FIELD(temp_s0, s32 *, 0);
        __repair_frame.f1C = M2C_FIELD(temp_s0, f32 *, 4);
        __repair_frame.f20 = M2C_FIELD(temp_s0, s32 *, 8);
        __repair_frame.f1C -= (f32) M2C_FIELD(M2C_FIELD(temp_s0, M2C_UNK **, 0x64), u16 *, 0x12) - *(f32 *)0x202E0C;
        M2C_FIELD(temp_s0, f32 *, 0x58) = 0;
        M2C_FIELD(temp_s0, f32 *, 0x5C) = 0;
        M2C_FIELD(temp_s0, f32 *, 0x60) = 0;
        { func_8029F170(&__repair_frame, 400.0f, 0x43960000, 0x43FA0000, 1); }
        M2C_FIELD(temp_s0, f32 *, 0x58) = (f32) M2C_FIELD(temp_s0, f32 *, 0x24);
        M2C_FIELD(temp_s0, f32 *, 0x5C) = (f32) M2C_FIELD(temp_s0, f32 *, 0x28);
        M2C_FIELD(temp_s0, f32 *, 0x60) = (f32) M2C_FIELD(temp_s0, f32 *, 0x2C);
    }
}
