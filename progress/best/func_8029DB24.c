void *func_8021E37C(s32);
s32 func_80222D10(void *, u32, s32, s32 *, void *);
extern s32 *D_8002C1B0;
extern s32 D_80036B9C;
extern s32 *D_8007BB24;
#define sp18 (*(s32 *)(sp + 0x18))
#define unksp1B (*(u8 *)(sp + 0x1B))
typedef struct {
    s16 m0;
    s16 m2;
    s16 m4;
    s16 m6;
    s16 m8;
    s16 mA;
    s32 mC;
    s16 m10;
    char pad12[0xE];
    s16 m20;
    char pad22[0xE];
    s16 m30;
    char pad32[0x26];
    f32 m58;
} Rec_func_8029DB24;

void func_8029DB24(void *arg0) {
  void *__repair_entry_var_t0;
    s32 *p8007BB24;
    s32 *__repair_phase_p8007BB24;
    u8 sp[8];
    s32 *var_v0;
    f32 temp_fs0;
    f32 temp_fs0f;
    f32 temp_fv0;
    f32 temp_fv0f_3;
    f32 temp_fv1;
    f32 temp_fv1_2;
    f32 temp_fv1f;
    f32 c215CFC;
    f32 var_ft0;
    f32 var_ft0f;
    f32 var_ft1;
    f32 var_fv0;
    f32 var_fv0_2;
    f32 var_fv0f;
    f32 var_fv1_2;
    f32 var_fv1f;
    f64 var_fv1;
    s32 temp_s0;
    s32 temp_v1;
    s32 var_t1;
    u32 var_a1_2;
    u32 var_s2;
    u32 var_s3;
    u32 var_t2;
    void *temp_a0;
    void *temp_a2;
void *__repair_phase_temp_a2;
    void *temp_a3;
    void *temp_v0;
    void *temp_v1_2;
    void *var_a2;
    void *var_s1;
    void *var_t0;

    if (D_8007BB24 != NULL) {
        do { temp_fv1 = (*(const f32 *)((s8 *)arg0 + 0x58)); } while (0);
        c215CFC = *(f32 *)0x215CFC;
        do {
            p8007BB24 = D_8007BB24;
            temp_a2 = (void *)(p8007BB24); temp_a2 = (void *)((char *)temp_a2 + (s32)((((*(const s8 *)((s8 *)arg0 + 0x73)) * 0x1E04) + 8)));
        } while (0);
        temp_fv0 = temp_fv1 + c215CFC;
        (((Rec_func_8029DB24 *) arg0)->m58) = temp_fv0;
        c215CFC = *(f32 *)0x215D00;
        if (c215CFC <= temp_fv1) {
            (((Rec_func_8029DB24 *) arg0)->m58) = c215CFC;
        }
        temp_fv0 = (*(const f32 *)((s8 *)arg0 + 0x58));
        c215CFC = *(f32 *)0x215D04;
        if (!(c215CFC <= temp_fv0)) {
            var_s2 = (s32) temp_fv0 - 1;
        } else {
            temp_fv0 -= c215CFC;
            var_a1_2 = (s32)temp_fv0 | 0x80000000;
            var_s2 = var_a1_2 - 1;
        }
        if (var_s2 >= 2U) {
            temp_fv1f = (*(const f32 *)((s8 *)arg0 + 0x50));
            if (temp_fv1f != *(f32 *)0x215D08) {
                temp_fv1 = (*(const f32 *)((s8 *)arg0 + 0x54));
                var_v0 = (s32 *)0x80030000;
                if (temp_fv1 != 0.0f) {
                    var_fv0 = (temp_fv1 / temp_fv1f) * *(f32 *)0x215D0C;
                    goto block_13;
                }
            } else {
                var_fv0 = *(f32 *)0x215D10;
                var_v0 = &D_80036B9C;
block_13:
                temp_fv0f_3 = *(f32 *)0x215D14;
                D_8002C1B0 = var_v0;
                if (!(temp_fv0f_3 <= var_fv0)) {
                    temp_s0 = (s32) var_fv0;
                } else {
                    temp_s0 = (s32) (var_fv0 - temp_fv0f_3) | 0x80000000;
                }
                temp_v1 = var_s2 + 1;
                do { var_fv1 = (f64) temp_v1; } while (0);
                temp_fs0f = ((*(const f32 *)((s8 *)temp_a2 + 0x1E00)) + *(f32 *)0x215D18) * (*(const f32 *)((s8 *)arg0 + 0x4C)) * *(f32 *)0x215D1C;
                sp18 = temp_s0;
                temp_s0 = unksp1B + 0x6415DA00;
                if (temp_v1 < 0) {
                    var_fv1 += *(f64 *)0x215D20;
                }
                temp_fs0 = temp_fs0f / (f32) var_fv1;
                var_s3 = 0;
                var_s1 = temp_a2;
                for (;;) {
                    temp_v0 = func_8021E37C(var_s2 * 4);
                    var_fv1f = temp_fs0f;
                    if (temp_v0 != NULL) {
                        var_t2 = 0;
                        __repair_phase_p8007BB24 = D_8007BB24;
                        var_t1 = *__repair_phase_p8007BB24;
                        var_a1_2 = 0;
                        __repair_phase_temp_a2 = var_s1 + (var_t1 * 0xC);
                        var_fv0f = (*(const f32 *)((s8 *)__repair_phase_temp_a2 + 0));
                        var_fv1_2 = (*(const f32 *)((s8 *)__repair_phase_temp_a2 + 4));
                        var_fv0_2 = (*(const f32 *)((s8 *)__repair_phase_temp_a2 + 8));
                        var_ft1 = var_fv0f;
                        var_ft0f = var_fv1_2;
                        var_ft0 = var_fv0_2;
                        if (var_s2 != 0) {
                            f32 temp_fv0f_a1;
                            f32 temp_fv0_a1;
                            var_t0 = __repair_phase_temp_a2;
                            var_a2 = temp_v0;
                            __repair_rows: {
                                var_t0 += 0xC;
                                var_t1 += 1;
                                (((Rec_func_8029DB24 *) var_a2)->m0) = (s16) (s32) var_fv0f;
                                (((Rec_func_8029DB24 *) var_a2)->m2) = (s16) (s32) var_fv1_2;
                                (((Rec_func_8029DB24 *) var_a2)->m4) = (s16) (s32) var_fv0_2;
                                temp_a3 = var_a2 + 0x10;
                                (((Rec_func_8029DB24 *) var_a2)->m10) = (s16) (s32) var_ft1;
                                (((Rec_func_8029DB24 *) temp_a3)->m2) = (s16) (s32) var_ft0f;
                                (((Rec_func_8029DB24 *) temp_a3)->m4) = (s16) (s32) var_ft0;
                                if (var_t1 == 0x1E) {
                                    var_t0 = var_s1;
                                    var_t1 = 0;
                                }
                                do { do { do { do { var_fv1f -= temp_fs0; } while (0); } while (0); } while (0); } while (0);
                                { { void *__fence_var_t0; do { __fence_var_t0 = __repair_entry_var_t0; } while (0); temp_fv0f_a1 = (*(const f32 *)((s8 *)__fence_var_t0 + 0)); } }
                                __repair_entry_var_t0 = var_t0;
                                { void *__fence_var_t0; do { __fence_var_t0 = var_t0; } while (0); temp_fv1_2 = (*(const f32 *)((s8 *)__fence_var_t0 + 4)); }
                                var_fv0f = temp_fv0f_a1 + var_fv1f;
                                { void *__fence_var_t0; do { __fence_var_t0 = var_t0; } while (0); temp_fv0_a1 = (*(const f32 *)((s8 *)__fence_var_t0 + 8)); }
                                var_fv0_2 = temp_fv0_a1;
                                var_fv0_2 += var_fv1f;
                                var_fv1_2 = temp_fv1_2 + var_fv1f;
                                var_ft1 = temp_fv0f_a1 - var_fv1f;
                                var_t2 += 1;
                                var_a1_2 += 4;
                                temp_a0 = var_a2 + 0x20;
                                temp_v1_2 = var_a2 + 0x30;
                                var_ft0 = temp_fv0_a1 - var_fv1f;
                                var_ft0f = temp_fv1_2 - var_fv1f;
                                (((Rec_func_8029DB24 *) var_a2)->m20) = (s16) (s32) var_ft1;
                                (((Rec_func_8029DB24 *) temp_a0)->m2) = (s16) (s32) var_ft0f;
                                (((Rec_func_8029DB24 *) temp_a0)->m4) = (s16) (s32) var_ft0;
                                (((Rec_func_8029DB24 *) var_a2)->m30) = (s16) (s32) var_fv0f;
                                (((Rec_func_8029DB24 *) temp_v1_2)->m2) = (s16) (s32) var_fv1_2;
                                (((Rec_func_8029DB24 *) temp_v1_2)->m4) = (s16) (s32) var_fv0_2;
                                (((Rec_func_8029DB24 *) var_a2)->m6) = 0;
                                (((Rec_func_8029DB24 *) var_a2)->mA) = 0;
                                (((Rec_func_8029DB24 *) var_a2)->m8) = 0;
                                (((Rec_func_8029DB24 *) var_a2)->mC) = temp_s0;
                                var_a2 += 0x40;
                                (((Rec_func_8029DB24 *) temp_a3)->m6) = 0;
                                (((Rec_func_8029DB24 *) temp_a3)->mA) = 0;
                                (((Rec_func_8029DB24 *) temp_a3)->m8) = 0;
                                (((Rec_func_8029DB24 *) temp_a3)->mC) = temp_s0;
                                (((Rec_func_8029DB24 *) temp_a0)->m6) = 0;
                                (((Rec_func_8029DB24 *) temp_a0)->mA) = 0;
                                (((Rec_func_8029DB24 *) temp_a0)->m8) = 0;
                                (((Rec_func_8029DB24 *) temp_a0)->mC) = temp_s0;
                                (((Rec_func_8029DB24 *) temp_v1_2)->m6) = 0;
                                (((Rec_func_8029DB24 *) temp_v1_2)->mA) = 0;
                                (((Rec_func_8029DB24 *) temp_v1_2)->m8) = 0;
                                (((Rec_func_8029DB24 *) temp_v1_2)->mC) = temp_s0;
                            }
                    if (var_t2 < var_s2) goto __repair_rows;
                        }
                        var_s3 += 1;
                        var_s1 += 0x300;
                        func_80222D10(temp_v0, var_a1_2, 4, D_8002C1B0, arg0);
                        if (var_s3 < 0xAU) {
                            continue;
                        }
                    }
                    break;
                }
            }
        }
    }
}
