/* machine draft (m2c) for gcc-2.7.2-kmc -G0 -mips3 -mgp32 -mfp32 -O2, tried by autopilot */

s32 func_802C5604(void *, void *, s32 *, s32);  /* extern */
extern s32 D_80044EB0;
extern void *D_80061A10;

typedef struct { f32 v; } Field_f32;
typedef struct { s16 v; } Field_s16;
typedef struct { s32 v; } Field_s32;
typedef struct { u16 v; } Field_u16;
typedef struct { void * v; } Field_void;
s32 func_802C54E4(void) {
    s32 *__base_D_80044EB0;
    void **__base_D_80061A10;
    f32 sp0[3];
    s32 *var_a2;
    f32 temp_ft0;
    f32 temp_ft0f;
    f32 temp_fv1;
    f32 temp_fv1f;
    long var_a3;
    s32 var_v0;
    void *temp_a0;
    void *temp_a1;
    void *temp_v0;
    void *temp_v0_2;
    void *temp_v0_3;
    void *temp_v1;
    void *temp_v1_2;

    __base_D_80044EB0 = &D_80044EB0;
    if (((((Field_s16 *) ((char *)(__base_D_80044EB0) + 0x16))->v)) != 0) {
        var_a2 = __base_D_80044EB0;
        var_a3 = 0;
loop_2:
        temp_v1 = ((((Field_void *) ((char *)(var_a2) + 0x1C))->v));
        var_v0 = 0;
        if (temp_v1 != (void *)-1) {
            temp_a1 = ((((Field_void *) ((char *)(var_a2) + 0x24))->v));
            if (temp_a1 != NULL) {
                __base_D_80061A10 = &D_80061A10;
                temp_a0 = ((((Field_void *) ((char *)(var_a2) + 0x20))->v));
                (*__base_D_80061A10) = temp_v1;
                if (temp_a0 != NULL) {
                    if (((((Field_s32 *) ((char *)(temp_a0) + 0x88))->v)) == 0) {
                        return func_802C5604(temp_a0, temp_a1, var_a2, var_a3);
                    }
                    temp_v0 = ((((Field_void *) ((char *)(var_a2) + 0x1C))->v));
                    (*__base_D_80061A10) = temp_v0;
                    temp_v1_2 = ((((Field_s32 *) ((char *)(temp_v0) + 0x1C))->v)) + (((((Field_u16 *) ((char *)(temp_a1) + 8))->v)) * 0x10);
                    if ((temp_v1_2 == NULL) || (temp_v0_2 = ((((Field_void *) ((char *)(var_a2) + 0x20))->v)), temp_fv1f = ((((Field_f32 *) ((char *)(temp_v1_2) + 0))->v)), temp_ft0f = ((((Field_f32 *) ((char *)(temp_v1_2) + 4))->v)), temp_v0_3 = temp_v0_2 + 0x34, temp_ft0 = ((((Field_f32 *) ((char *)(temp_v1_2) + 8))->v)), sp0[0] = (temp_fv1f * ((((Field_f32 *) ((char *)(temp_v0_2) + 0x34))->v))) + (temp_ft0f * ((((Field_f32 *) ((char *)(temp_v0_3) + 4))->v))) + (temp_ft0 * ((((Field_f32 *) ((char *)(temp_v0_3) + 8))->v))), temp_fv1 = (temp_fv1f * ((((Field_f32 *) ((char *)(temp_v0_3) + 0xC))->v))) + (temp_ft0f * ((((Field_f32 *) ((char *)(temp_v0_3) + 0x10))->v))) + (temp_ft0 * ((((Field_f32 *) ((char *)(temp_v0_3) + 0x14))->v))), sp0[1] = temp_fv1, sp0[2] = (temp_fv1f * ((((Field_f32 *) ((char *)(temp_v0_3) + 0x18))->v))) + (temp_ft0f * ((((Field_f32 *) ((char *)(temp_v0_3) + 0x1C))->v))) + (temp_ft0 * ((((Field_f32 *) ((char *)(temp_v0_3) + 0x20))->v))), var_v0 = 1, !(temp_fv1 < *(f32 *)0x218498))) {
                        goto block_10;
                    }
                    /* Duplicate return node #12. Try simplifying control flow for better match */
                    return var_v0;
                }
block_10:
                var_a3 += 1;
                var_a2 += 3;
                if (var_a3 >= 5) {
                    goto block_11;
                }
                do { goto loop_2; } while (0);
            }
        }
        /* Duplicate return node #12. Try simplifying control flow for better match */
        return var_v0;
    }
block_11:
    var_v0 = 0;
    return var_v0;
}
