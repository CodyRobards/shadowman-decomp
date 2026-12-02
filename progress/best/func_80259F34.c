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

s32 func_80109318(s32, s32 *, s32); /* extern */
s32 func_80237428();
extern s32 D_8002D2B4;
extern char D_8002DFD8[];
extern char D_8002E008[];
extern void *D_8005E9F0;
extern s32 D_80069738;
extern s32 D_800698A0;

typedef struct { f32 __repair_v[3]; } __repair_vec3;
typedef struct { s16 f0; u8 pad_2[0x2]; f32 f4; f32 f8; f32 fC; f32 f10; f32 f14; f32 f18; u8 f1C; u8 f1D; u8 f1E; u8 pad_1F[0x11]; s32 f30; u8 pad_34[0x14]; f32 f48; } PtrRec_var_s0;
typedef struct { unsigned char pad[44]; int value; } __repair_field_2C;
void func_80259F34(void *arg0) {
int __repair_constant = 0xFF;

    s32 *var_s2;
    f32 temp_a3;
    f32 temp_fs0;
    f32 temp_fv0;
    s32 temp_v0;
    s32 temp_v1;
    s32 var_s4;
    void *temp_s0;
    void *temp_s1;
    void *var_s0;
    void *var_s3;

    { { temp_s1 = M2C_FIELD(arg0, void **, 8); } }
    temp_s0 = M2C_FIELD(temp_s1, void **, 0x6C);
    temp_v0 = M2C_FIELD(temp_s0, s32 *, 0);
    switch (temp_v0) {                              /* irregular */
    case 0:
        (*(__repair_vec3 *) ((s8 *) (temp_s0) + 0x10)) = (*(__repair_vec3 *) ((s8 *) (temp_s1) + 0x24));
        M2C_FIELD(temp_s0, s32 *, 0) = 1;
        { M2C_FIELD(temp_s1, s16 *, 0x7A) = 0; }
        break;
    case 1:
        if (M2C_FIELD(temp_s1, s16 *, 0x7A) == 1) {
            temp_a3 = M2C_FIELD(temp_s0, f32 *, 0x10);
            { { M2C_FIELD(temp_s1, f32 *, 0x24) = temp_a3; } }
            M2C_FIELD(temp_s1, f32 *, 0x28) = (f32) M2C_FIELD(temp_s0, f32 *, 0x14);
            M2C_FIELD(temp_s1, f32 *, 0x2C) = (f32) M2C_FIELD(temp_s0, f32 *, 0x18);
            M2C_FIELD(temp_s0, s32 *, 0) = 2;
            func_80109318(0x174, D_8002E008, 0);
        }
        break;
    case 2:
        temp_fv0 = M2C_FIELD(temp_s1, f32 *, 0x2C) + (D_80074BC0 * *(f32 *)0x203914);
        { { M2C_FIELD(temp_s1, f32 *, 0x2C) = temp_fv0; } }
        if (*(f32 *)0x203918 < (temp_fv0 - M2C_FIELD(temp_s0, f32 *, 0x18))) {
            { { M2C_FIELD(temp_s1, s16 *, 0x7A) = 0; } }
            M2C_FIELD(temp_s0, s32 *, 0) = 1;
        }
        break;
    }
    if (M2C_FIELD(temp_s0, s32 *, 0) == 2) {
        var_s4 = 0;
        temp_fs0 = *(f32 *)0x20391C;
        var_s2 = D_8002DFD8;
        var_s3 = temp_s0;
        loop_0: {
            var_s0 = ((__repair_field_2C *)var_s3)->value;
            if ((M2C_FIELD(temp_s1, s8 *, 0x71) == D_8002D2B4) && (D_800698A0 == M2C_FIELD(D_8005E9F0, s32 *, 0x10))) {
                if ((var_s0 == NULL) || (((__repair_field_2C *)var_s0)->value != arg0)) {
                    s32 temp_v0_a1;
                    temp_v0_a1 = func_80237428();
                    if (temp_v0_a1 != -1) {
                        var_s0 = D_800698A0 + (temp_v0_a1 * 0x5C);
                        ((__repair_field_2C *)var_s3)->value = var_s0;
                        ((__repair_field_2C *)var_s0)->value = arg0;
                        ((PtrRec_var_s0 *) var_s0)->f18 = temp_fs0;
                        ((PtrRec_var_s0 *) var_s0)->f48 = temp_fs0;
                        ((PtrRec_var_s0 *) var_s0)->f0 = 6;
                        ((PtrRec_var_s0 *) var_s0)->f10 = *(f32 *)(f32 *)0x203920;
                        ((PtrRec_var_s0 *) var_s0)->f14 = *(f32 *)(f32 *)0x203924;
                        ((PtrRec_var_s0 *) var_s0)->f1C = __repair_constant;
                        ((PtrRec_var_s0 *) var_s0)->f1D = __repair_constant;
                        ((PtrRec_var_s0 *) var_s0)->f1E = __repair_constant;
                        (*(__repair_vec3 *) ((s8 *) (var_s0) + 0x20)) = (*(__repair_vec3 *) ((s8 *) (var_s0) + 4));
                    }
                }
                if (var_s0 != NULL) {
                    ((PtrRec_var_s0 *) var_s0)->f4 = (f32) (M2C_FIELD(temp_s1, f32 *, 0x24) + M2C_FIELD(var_s2, f32 *, 0));
                    ((PtrRec_var_s0 *) var_s0)->f8 = (f32) (M2C_FIELD(temp_s1, f32 *, 0x28) + M2C_FIELD(var_s2, f32 *, 4));
                    ((PtrRec_var_s0 *) var_s0)->fC = (f32) (M2C_FIELD(temp_s1, f32 *, 0x2C) + M2C_FIELD(var_s2, f32 *, 8));
                    goto block_22;
                }
            } else {
block_22:
                if (var_s0 != NULL) {
                    ((PtrRec_var_s0 *) var_s0)->f30 = (s32) (D_80069738 + 1);
                }
            }
            var_s2 += 3;
            var_s4 += 1;
            var_s3 += 4;
        } if (var_s4 < 3) { goto loop_0; }
    }
}
