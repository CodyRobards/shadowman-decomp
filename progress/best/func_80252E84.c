/* machine draft (m2c) for sn-n64-281 -G0 -mips3 -O2 -mgas -meb -mcpu=VR4300 -mhard-float -mfp64, tried by autopilot */
#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (((struct { __typeof__(*(type_ptr)0) v; } *)((s8 *)(expr) + (offset)))->v)
#define M2C_BITWISE(type, expr) ((type)(expr))
#define M2C_ERROR(desc) (0)
#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif

M2C_UNK func_80295DBC(void); /* extern */
extern f32 D_80074BC0;
extern M2C_UNK D_80075568;

typedef struct { int value; } __repair_field_0;
void func_80252E84(void *arg0) {
    M2C_UNK *__base_D_80075568;
    s32 __repair_store_0;
    f32 __repair_store_1;
    s32 __repair_store_2;
    f32 temp_fv0;
    f32 temp_fv0_2;
    f32 temp_fv0_3;
    f32 temp_fv0f;
    s16 temp_a2;
    u32 temp_v1;
    void *temp_a0;
    void *temp_a1;
    f32 temp;
    f32 temp_copy;

    temp_a1 = M2C_FIELD(arg0, void **, 8);
    temp_a2 = M2C_FIELD(temp_a1, s16 *, 0x7A);
    temp_a0 = M2C_FIELD(temp_a1, void **, 0x6C);
    switch (temp_a2) {                              /* switch 1; irregular */
    case 0x0:                                       /* switch 1 */
        if (((__repair_field_0 *)temp_a0)->value == 0) {
            __repair_store_0 = (s32) M2C_FIELD(temp_a1, s32 *, 0x24);
            __repair_store_1 = (f32) M2C_FIELD(temp_a1, f32 *, 0x28);
            __repair_store_2 = (s32) M2C_FIELD(temp_a1, s32 *, 0x2C);
            M2C_FIELD(temp_a0, s32 *, 4) = __repair_store_0;
            M2C_FIELD(temp_a0, f32 *, 8) = __repair_store_1;
            M2C_FIELD(temp_a0, s32 *, 0xC) = __repair_store_2;
            temp_copy = (f32) M2C_FIELD(temp_a1, f32 *, 0x28);
            ((__repair_field_0 *)temp_a0)->value = 1U;
            M2C_FIELD(temp_a0, f32 *, 0x10) = temp_copy;
            return;
        }
        return;
    case 0x1:                                       /* switch 1 */
        temp_v1 = ((__repair_field_0 *)temp_a0)->value;
        switch (temp_v1) {                          /* switch 2; irregular */
        case 1:
        default:                                    /* switch 2 */
            if (temp_v1 != temp_a2) {
                return;
            }
            temp_fv0 = M2C_FIELD(temp_a0, f32 *, 8) + *(f32 *)0x203344;
            M2C_FIELD(temp_a0, f32 *, 0x10) = temp_fv0;
            if (M2C_FIELD(temp_a1, f32 *, 0x28) != temp_fv0) {
                ((__repair_field_0 *)temp_a0)->value = 2U;
                return;
            }
            return;
        case 2:                                     /* switch 2 */
            temp = D_80074BC0 * *(f32 *)0x203348;
            temp_fv0f = temp;
            M2C_FIELD(temp_a1, f32 *, 0x28) = (f32) (M2C_FIELD(temp_a1, f32 *, 0x28) + temp_fv0f);
            __base_D_80075568 = &D_80075568;
            M2C_FIELD(__base_D_80075568, f32 *, 0x28) = (f32) (M2C_FIELD(__base_D_80075568, f32 *, 0x28) + temp_fv0f);
            if (M2C_FIELD(temp_a1, f32 *, 0x28) > M2C_FIELD(temp_a0, f32 *, 0x10)) {
                M2C_FIELD(temp_a1, f32 *, 0x28) = M2C_FIELD(temp_a0, f32 *, 0x10);
                ((__repair_field_0 *)temp_a0)->value = 5U;
                M2C_FIELD(temp_a0, f32 *, 0x10) = *(f32 *)(f32 *)0x20334C;
                return;
            }
            break;
        case 5:                                     /* switch 2 */
            temp_fv0_2 = M2C_FIELD(temp_a0, f32 *, 0x10) - D_80074BC0;
            M2C_FIELD(temp_a0, f32 *, 0x10) = temp_fv0_2;
            if (temp_fv0_2 < 0.0f) {
                ((__repair_field_0 *)temp_a0)->value = (u32) temp_a2;
                func_80295DBC();
                return;
            }
            break;
        }
        break;
    case 0xC8:                                      /* switch 1 */
        temp_fv0_3 = M2C_FIELD(temp_a0, f32 *, 8) + *(f32 *)0x203350;
        M2C_FIELD(temp_a0, f32 *, 0x10) = temp_fv0_3;
        M2C_FIELD(temp_a1, f32 *, 0x28) = temp_fv0_3;
        ((__repair_field_0 *)temp_a0)->value = 3U;
        break;
    }
}
