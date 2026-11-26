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

M2C_UNK func_80103B98(s32);                         /* extern */
M2C_UNK func_802737DC(s32);                         /* extern */
extern s32 D_8007AFAC;
extern void *D_8007BD80;
extern void *D_8007BD88;
extern s32 D_8007BD8C;

typedef struct {
    s32 m0;
    s32 m4;
    s32 m8;
    char padC[0x8];
    s8 m14;
    s8 m15;
    char pad16[0x1];
    s8 m17;
    char pad18[0x1];
    s8 m19;
    char pad1A[0x6];
    s32 m20;
    s32 m24;
    void *m28;
    void *m2C;
} Rec_func_802B7394_arg0;
typedef struct {
    char pad0[0x2C];
    void *m2C;
} Rec_func_802B7394_temp_v1_2;
typedef struct {
    char pad0[0x28];
    void *m28;
} Rec_func_802B7394_temp_v1;
typedef struct {
    char pad0[0x2C];
    void *m2C;
} Rec_func_802B7394_temp_v1_3;

void func_802B7394(void *arg0, s32 arg1) {
    s32 temp_a0;
    s32 temp_a0_2;
    s32 temp_a1;
    void *temp_a0_3;
    void *temp_v1;
    void *temp_v1_2;
    void *temp_v1_3;

    temp_a1 = arg1 & 1;
    (((Rec_func_802B7394_arg0 *) arg0)->m0) = 0;
    (((Rec_func_802B7394_arg0 *) arg0)->m8) = 0;
    (((Rec_func_802B7394_arg0 *) arg0)->m14) = 0;
    (((Rec_func_802B7394_arg0 *) arg0)->m15) = 0;
    (((Rec_func_802B7394_arg0 *) arg0)->m17) = 0;
    (((Rec_func_802B7394_arg0 *) arg0)->m19) = 0;
    if (temp_a1 == 0) {
        D_8007AFAC = (((Rec_func_802B7394_arg0 *) arg0)->m4);
        func_802737DC(temp_a1);
    }
    temp_a0 = (((Rec_func_802B7394_arg0 *) arg0)->m20);
    if (temp_a0 != 0) {
        func_80103B98(temp_a0);
    }
    temp_a0_2 = (((Rec_func_802B7394_arg0 *) arg0)->m24);
    if (temp_a0_2 != 0) {
        func_80103B98(temp_a0_2);
    }
    temp_v1 = (((Rec_func_802B7394_arg0 *) arg0)->m2C);
    (((Rec_func_802B7394_arg0 *) arg0)->m20) = 0;
    if (temp_v1 == NULL) {
        temp_v1_2 = (((Rec_func_802B7394_arg0 *) arg0)->m28);
        D_8007BD88 = temp_v1_2;
        if (temp_v1_2 != NULL) {
            (((Rec_func_802B7394_temp_v1_2 *) temp_v1_2)->m2C) = NULL;
        }
    } else {
        (((Rec_func_802B7394_temp_v1 *) temp_v1)->m28) = (void *) (((Rec_func_802B7394_arg0 *) arg0)->m28);
        temp_v1_3 = (((Rec_func_802B7394_arg0 *) arg0)->m28);
        if (temp_v1_3 != NULL) {
            (((Rec_func_802B7394_temp_v1_3 *) temp_v1_3)->m2C) = (void *) (((Rec_func_802B7394_arg0 *) arg0)->m2C);
        }
    }
    temp_a0_3 = D_8007BD80;
    D_8007BD80 = arg0;
    (((Rec_func_802B7394_arg0 *) arg0)->m28) = temp_a0_3;
    D_8007BD8C -= 1;
}
