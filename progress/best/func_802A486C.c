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

void *func_80296BC0(M2C_UNK *, M2C_UNK, M2C_UNK *); /* extern */
extern void *D_80036B08;
extern M2C_UNK D_80036D20;
extern M2C_UNK D_80075568;

typedef struct {
    char pad0[0xC];
    s32 mC;
    char pad10[0x63];
    s8 m73;
} Rec_func_802A486C_D_80036B08;
typedef struct {
    char pad0[0x50];
    f32 m50;
    f32 m54;
    char pad58[0x1B];
    s8 m73;
} Rec_func_802A486C_temp_v0;

void func_802A486C(s8 arg0) {
    void *temp_v0;

    if (arg0 != 1) {
        if (arg0 != 0) {
            if (arg0 != 2) {
                return;
            }
            if ((D_80036B08 != NULL) && ((((Rec_func_802A486C_D_80036B08 *) D_80036B08)->m73) < 2)) {
                (((Rec_func_802A486C_D_80036B08 *) D_80036B08)->m73) = arg0;
            }
        } else if (D_80036B08 == NULL) {
            temp_v0 = func_80296BC0(&D_80075568, 0, &D_80036D20);
            D_80036B08 = temp_v0;
            if (temp_v0 != NULL) {
                (((Rec_func_802A486C_temp_v0 *) temp_v0)->m73) = 0;
                (((Rec_func_802A486C_temp_v0 *) temp_v0)->m50) = *(f32 *)(f32 *)0x216170;
                (((Rec_func_802A486C_temp_v0 *) temp_v0)->m54) = *(f32 *)(f32 *)0x216174;
                (((Rec_func_802A486C_D_80036B08 *) D_80036B08)->mC) = 0;
            }
        }
    } else if ((D_80036B08 != NULL) && ((((Rec_func_802A486C_D_80036B08 *) D_80036B08)->m73) == 0)) {
        (((Rec_func_802A486C_D_80036B08 *) D_80036B08)->m73) = arg0;
    }
}
