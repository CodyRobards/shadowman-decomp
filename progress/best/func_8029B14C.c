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
/* machine draft (m2c) for sn-n64-281 -G0 -mips3 -O2 -mgas -meb -mcpu=VR4300 -mhard-float -mfp64, tried by autopilot */

f32 func_8022EBE8(f32);                             /* extern */
f32 func_8022EC3C(f32);                             /* extern */
s32 func_80239AEC();
void *func_80296BC0();
extern char D_80036D98[];

/* Warning: Gap in callee-saved word stack region.
 * Saved: [0x60, 0x64, 0x68, 0x78, 0x7c, 0x80, 0x84], gap at: 0x6c. */
typedef struct {
    f32 m0;
    f32 m4;
    f32 m8;
    f32 mC;
    char pad10[0x8];
    f32 m18;
    f32 m1C;
    f32 m20;
    char pad24[0x28];
    f32 m4C;
    f32 m50;
    f32 m54;
    f32 m58;
    f32 m5C;
    char pad60[0xC];
    u32 m6C;
    char pad70[0x2];
    s8 m72;
} Rec_func_8029B14C_temp_v0;
typedef struct {
    f32 m0;
    f32 m4;
    f32 m8;
} Rec_func_8029B14C_arg1;

void *func_8029B14C(s32 arg0, void *arg1, f32 arg2, f32 arg3, s32 arg4) {
    f32 temp_copy;
    union {
        unsigned char bytes[80];
        struct { f32 value; } view_sp10;
        struct { unsigned char pad[4]; f32 value; } view_sp14;
        struct { unsigned char pad[8]; s32 value; } view_sp18;
        struct { unsigned char pad[16]; f32 value; } view_sp20;
        struct { unsigned char pad[20]; f32 value; } view_sp24;
        struct { unsigned char pad[24]; f32 value; } view_sp28;
        struct { unsigned char pad[32]; f32 value; } view_sp30;
        struct { unsigned char pad[36]; f32 value; } view_sp34;
        struct { unsigned char pad[40]; f32 value; } view_sp38;
        struct { unsigned char pad[44]; f32 value; } view_sp3C;
        struct { unsigned char pad[48]; f32 value; } view_sp40;
        struct { unsigned char pad[52]; f32 value; } view_sp44;
        struct { unsigned char pad[56]; f32 value; } view_sp48;
        struct { unsigned char pad[60]; f32 value; } view_sp4C;
        struct { unsigned char pad[64]; f32 value; } view_sp50;
    } m2c_initial_frame;

             
             
             
             
             
             
             
    f32 temp_fs0;
    f32 temp_fs0_1;
    f32 temp_ft1;
    f32 temp_ft1f;
    f32 temp_fv0;
    f32 temp_fv0_2;
    f32 temp_fv0f;
    f32 temp_fv0f_2;
    f32 temp_fv1;
    void *temp_v0;

    temp_v0 = func_80296BC0(arg0, 0, D_80036D98);
    if (temp_v0 != NULL) {
        temp_fv0 = *(f32 *)0x215B50;
        (((Rec_func_8029B14C_temp_v0 *) temp_v0)->m6C) = 7;
        (((Rec_func_8029B14C_temp_v0 *) temp_v0)->m54) = temp_fv0;
        (((Rec_func_8029B14C_temp_v0 *) temp_v0)->m50) = temp_fv0;
        (((Rec_func_8029B14C_temp_v0 *) temp_v0)->m58) = (f32) *(f32 *)0x215B54;
        temp_fv0f = *(f32 *)0x215B5C;
        (((Rec_func_8029B14C_temp_v0 *) temp_v0)->m4C) = temp_fv0f;
        (((Rec_func_8029B14C_temp_v0 *) temp_v0)->mC) = temp_fv0f;
        temp_fs0_1 = *(f32 *)0x215B58;
        (((Rec_func_8029B14C_temp_v0 *) temp_v0)->m0) += func_8022EBE8(temp_fs0_1);
        (((Rec_func_8029B14C_temp_v0 *) temp_v0)->m4) += func_8022EBE8(temp_fs0_1);
        temp_fs0 = *(f32 *)0x215B60;
        (((Rec_func_8029B14C_temp_v0 *) temp_v0)->m8) += func_8022EBE8(temp_fs0);
        m2c_initial_frame.view_sp10.value = func_8022EBE8(temp_fs0);
        m2c_initial_frame.view_sp14.value = func_8022EBE8(temp_fs0);
        m2c_initial_frame.view_sp18.value = 0;
        func_80239AEC(&m2c_initial_frame.view_sp10.value, &m2c_initial_frame.view_sp30.value);
        temp_fv1 = (((Rec_func_8029B14C_arg1 *) arg1)->m0);
        temp_ft1f = (((Rec_func_8029B14C_arg1 *) arg1)->m4);
        temp_ft1 = (((Rec_func_8029B14C_arg1 *) arg1)->m8);
        temp_fv0f_2 = ((temp_ft1f * m2c_initial_frame.view_sp40.value) + (temp_ft1 * m2c_initial_frame.view_sp44.value));
        temp_fv0f_2 += (((temp_fv1 * m2c_initial_frame.view_sp3C.value)));
        m2c_initial_frame.view_sp20.value = (temp_fv1 * m2c_initial_frame.view_sp30.value) + (temp_ft1f * m2c_initial_frame.view_sp34.value) + (temp_ft1 * m2c_initial_frame.view_sp38.value);
        m2c_initial_frame.view_sp24.value = temp_fv0f_2;
        m2c_initial_frame.view_sp28.value = (temp_fv1 * m2c_initial_frame.view_sp48.value) + (temp_ft1f * m2c_initial_frame.view_sp4C.value) + (temp_ft1 * m2c_initial_frame.view_sp50.value);
        __repair_rows: { temp_fv0_2 = func_8022EC3C(*(f32 *)0x215B64) + *(f32 *)0x215B68; }
if (0) goto __repair_rows;
        (((Rec_func_8029B14C_temp_v0 *) temp_v0)->m18) = (f32) (m2c_initial_frame.view_sp20.value * temp_fv0_2);
        temp_copy = (f32) (((Rec_func_8029B14C_temp_v0 *) temp_v0)->m4C);
        do { } while (0);
        (((Rec_func_8029B14C_temp_v0 *) temp_v0)->m1C) = (f32) (temp_fv0f_2 * temp_fv0_2);
        (((Rec_func_8029B14C_temp_v0 *) temp_v0)->m5C) = arg2;
        (((Rec_func_8029B14C_temp_v0 *) temp_v0)->m54) = arg3;
        (((Rec_func_8029B14C_temp_v0 *) temp_v0)->m50) = arg3;
        (((Rec_func_8029B14C_temp_v0 *) temp_v0)->mC) = temp_copy;
        (((Rec_func_8029B14C_temp_v0 *) temp_v0)->m72) = (s8) arg4;
        do { (((Rec_func_8029B14C_temp_v0 *) temp_v0)->m20) = (f32) (m2c_initial_frame.view_sp28.value * temp_fv0_2); } while (0);
    }
    return temp_v0;
}
