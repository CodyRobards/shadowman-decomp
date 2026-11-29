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

f32 sqrtf();              /* extern */
s32 func_80109918(void *, M2C_UNK, s16);            /* extern */
M2C_UNK func_802A64B0(void *, M2C_UNK);             /* extern */
M2C_UNK func_802A6508(M2C_UNK, f32);                /* extern */
void func_802A6588(s32, void *);              /* extern */
extern s32 D_80036B1C[3];

void func_802B6C20(void *arg0, s32 arg1, void *arg2) {
    f32 temp_fa0;
    f32 temp_fv0;
    f32 temp_fv0_2;
    f32 temp_fv0_3;
    f32 temp_fv0_4;
    void *temp_s0;

    if (arg1 == 3) {
        temp_fv0 = *(f32 *)0x216B44;
        do { M2C_FIELD(arg0, u8 *, 0x51) = (u8) (M2C_FIELD(arg0, u8 *, 0x51) + 1); } while (0);
        M2C_FIELD(arg0, f32 *, 0x2C) = temp_fv0;
        M2C_FIELD(arg0, f32 *, 0x30) = temp_fv0;
        M2C_FIELD(arg0, s32 *, 0x84) = D_80036B1C[0];
        M2C_FIELD(arg0, s32 *, 0x88) = D_80036B1C[1];
        M2C_FIELD(arg0, s32 *, 0x8C) = D_80036B1C[2];
        if (!(M2C_FIELD(arg0, u8 *, 0x50) & 4)) {
            func_802A6508(0x3F, M2C_FIELD(&D_80036B1C, f32 *, 0));
            M2C_FIELD(arg0, u8 *, 0x50) = (u8) (M2C_FIELD(arg0, u8 *, 0x50) | 4);
        }
    } else if (arg1 == 2) {
        func_802A6588(arg0, arg2);
        temp_fv0_2 = *(f32 *)0x216B48;
        M2C_FIELD(arg0, u8 *, 0x51) = (u8) (M2C_FIELD(arg0, u8 *, 0x51) + 1);
        M2C_FIELD(arg0, f32 *, 0x2C) = temp_fv0_2;
        M2C_FIELD(arg0, f32 *, 0x30) = temp_fv0_2;
        func_802A64B0(arg0, 2);
        M2C_FIELD(arg0, f32 *, 0x84) = (f32) M2C_FIELD(&D_80036B1C, f32 *, 0);
        M2C_FIELD(arg0, f32 *, 0x88) = (f32) M2C_FIELD(&D_80036B1C, f32 *, 4);
        M2C_FIELD(arg0, s32 *, 0x8C) = (s32) M2C_FIELD(&D_80036B1C, s32 *, 8);
    } else if (arg1 == 0) {
        temp_s0 = M2C_FIELD(M2C_FIELD(arg2, M2C_UNK **, 0), s32 *, 0x1C) + (M2C_FIELD(M2C_FIELD(arg2, M2C_UNK **, 4), u16 *, 8) * 0x10);
        temp_fa0 = M2C_FIELD(temp_s0, f32 *, 0);
        temp_fv0_3 = M2C_FIELD(temp_s0, f32 *, 8);
        M2C_FIELD(arg0, f32 *, 0x84) = sqrtf(sqrtf((temp_fa0 * temp_fa0) + (temp_fv0_3 * temp_fv0_3)), -M2C_FIELD(temp_s0, f32 *, 4), arg0);
        M2C_FIELD(arg0, f32 *, 0x88) = sqrtf(-M2C_FIELD(temp_s0, f32 *, 0), -M2C_FIELD(temp_s0, f32 *, 8));
        M2C_FIELD(arg0, s32 *, 0x8C) = 0;
        M2C_FIELD(arg0, u8 *, 0x50) = (u8) (M2C_FIELD(arg0, u8 *, 0x50) | 4);
        M2C_FIELD(arg0, f32 *, 0x6C) = (f32) M2C_FIELD(&D_80036B1C, f32 *, 0);
        M2C_FIELD(arg0, f32 *, 0x70) = (f32) M2C_FIELD(&D_80036B1C, f32 *, 4);
        M2C_FIELD(arg0, s32 *, 0x74) = (s32) M2C_FIELD(&D_80036B1C, s32 *, 8);
        do { do { func_802A64B0(arg0, 2); } while (0); } while (0);
        temp_fv0_4 = *(f32 *)0x216B4C;
        do { do { M2C_FIELD(arg0, u8 *, 0x51) = (u8) (M2C_FIELD(arg0, u8 *, 0x51) + 1); } while (0); } while (0);
        M2C_FIELD(arg0, f32 *, 0x2C) = temp_fv0_4;
        M2C_FIELD(arg0, f32 *, 0x30) = temp_fv0_4;
        do { do { M2C_FIELD(arg0, s32 *, 0x1C) = func_80109918(arg0 + 0x54, 0x7F, *(s16 *)0x216C40); } while (0); } while (0);
    }
    do { do { M2C_FIELD(arg0, f32 *, 0x90) = (f32) M2C_FIELD(arg0, f32 *, 0x6C); } while (0); } while (0);
    do { do { M2C_FIELD(arg0, f32 *, 0x94) = (f32) M2C_FIELD(arg0, f32 *, 0x70); } while (0); } while (0);
    do { do { M2C_FIELD(arg0, s32 *, 0x98) = (s32) M2C_FIELD(arg0, s32 *, 0x74); } while (0); } while (0);
}
