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

M2C_UNK func_80103480(s32, s32);          /* extern */
M2C_UNK func_8022F7D0(s32, s32);                    /* extern */
M2C_UNK func_80230048(s32, s32);                    /* extern */
extern s32 D_80059870;
extern s32 D_80059874;
extern u16 D_80059880;

typedef struct {
    u16 m0;
    u16 m2;
} Rec_func_802300F8_temp_v1;
typedef struct {
    u16 m0;
    u16 m2;
} Rec_func_802300F8_temp_a2;
typedef struct {
    u16 m0;
    u16 m2;
} Rec_func_802300F8_temp_v1_3;
typedef struct {
    u16 m0;
    u16 m2;
} Rec_func_802300F8_temp_v0_2;
typedef struct {
    u16 m0;
    char pad2[0x2];
    s32 m4;
} Rec_func_802300F8_temp_v0_3;
typedef struct {
    char pad0[0x2];
    u16 m2;
} Rec_func_802300F8_var_v1;

void func_802300F8(void) {
    s32 var_a3;
    s32 var_v0;
    u16 *var_v1;
    
    u16 temp_v0;
    u16 temp_v1_2;
    u32 var_a1;
    u32 var_s0;
    u32 var_s2;
    u32 var_v0_2;
    u32 var_v1_2;
    void *temp_a2;
    void *temp_v0_2;
    void *temp_v0_3;
    void *temp_v1;
    void *temp_v1_3;
    u16 temp;

    if ((D_80059874 != 0) && (var_s2 = -1U, var_s0 = 0, (D_80059880 != 0))) {
        var_v0 = 0 * 8;
for (;;)
{
        temp_v1 = var_v0 + D_80059874;
        if ((((Rec_func_802300F8_temp_v1 *) temp_v1)->m0) == 0xFFFF) {
            var_s2 = var_s0;
        } else {
            var_s0 += (((Rec_func_802300F8_temp_v1 *) temp_v1)->m2);
            var_v0 = var_s0 * 8;
            temp = (u16) D_80059880;
            if (var_s0 < temp) {
                continue;
            }
        }
break;
}
        if (var_s0 < (u16) D_80059880) {
for (;;)
{
            temp_a2 = (var_s0 * 8) + D_80059874;
            temp_v0 = (((Rec_func_802300F8_temp_a2 *) temp_a2)->m0);
            if (temp_v0 != 0xFFFF) {
                if (!(temp_v0 & 0x8000)) {
                    do { var_a3 = 1; } while (0);
                    if (var_s2 != -1U) {
                        var_v0 = (((Rec_func_802300F8_temp_a2 *) temp_a2)->m2);
                        var_a1 = 0;
                        if (var_v0 != 0) {
                            var_v0_2 = var_s2;
                            __repair_rows: {
                                temp_v1_2 = *(s32 *)((var_v0_2 * 8) + D_80059874);
                                if ((temp_v1_2 != 0xFFFF) && (temp_v1_2 != *(s32 *)(((var_s0 + var_a1) * 8) + D_80059874))) {
                                    do { var_a3 = 0; } while (0);
                                }
                                var_a1 += 1;
                                var_v0_2 = var_s2 + var_a1;
                            }
if (var_a1 < var_v0) goto __repair_rows;
                        }
                        if (var_a3 == 0) {
                            u16 *var_v1_a1;
                            var_v1_a1 = (var_s0 * 8) + D_80059874;
                            var_s0 += (((Rec_func_802300F8_var_v1 *) var_v1_a1)->m2); goto block_25;
                        }
                        func_80103480(M2C_FIELD(((var_s2 * 8) + D_80059874), s32 *, 4), M2C_FIELD(((var_s0 * 8) + D_80059874), s32 *, 4));
                        var_a1 = 0;
                        if (var_v0 != 0) {
                            do { var_v1_2 = var_s2; } while (0);
                            do {
                                temp_v0_2 = ((var_s0 + var_a1) * 8) + D_80059874;
                                temp_v1_3 = (var_v1_2 * 8) + D_80059874;
                                (((Rec_func_802300F8_temp_v1_3 *) temp_v1_3)->m0) = (u16) (((Rec_func_802300F8_temp_v0_2 *) temp_v0_2)->m0);
                                var_a1 += 1;
                                (((Rec_func_802300F8_temp_v1_3 *) temp_v1_3)->m2) = (u16) (((Rec_func_802300F8_temp_v0_2 *) temp_v0_2)->m2);
                                (((Rec_func_802300F8_temp_v0_2 *) temp_v0_2)->m0) = 0xFFFFU;
                                (((Rec_func_802300F8_temp_v0_2 *) temp_v0_2)->m2) = 0U;
                                do { var_v1_2 = var_s2 + var_a1; } while (0);
                            } while (var_a1 < var_v0);
                        }
                        func_80230048(M2C_FIELD(((var_s0 * 8) + D_80059874), s32 *, 4), M2C_FIELD(((var_s2 * 8) + D_80059874), s32 *, 4));
                        temp_v0_3 = (var_s2 * 8) + D_80059874;
                        func_8022F7D0(D_80059870 + ((((Rec_func_802300F8_temp_v0_3 *) temp_v0_3)->m0) << 5), (((Rec_func_802300F8_temp_v0_3 *) temp_v0_3)->m4));
                        return;
                    }
                }
                var_v1 = (var_s0 * 8) + D_80059874;
                if (*var_v1 == 0xFFFF) {
                    goto block_24;
                }
var_s0 += (((Rec_func_802300F8_var_v1 *) var_v1)->m2);
block_25:
                goto block_26;
            }
block_24:
            var_s0 += 1;
block_26:
            if (var_s0 >= (u16) D_80059880) {

            } else {
                continue;
            }
break;
}
        }
    }
}
