f32 func_801132A0(f32);
f32 func_80113BE0(f32);

typedef struct { char pad0[0x64]; void *m64; } Rec_arg0;
typedef struct {
    char pad0[0x18];
    s32 m18;
    char pad1C[0x4];
    void *m20;
    s32 m24;
    s32 m28;
    char pad2C[0xA];
    u16 m36;
} Rec_temp_v0;
typedef struct { s16 m0; char pad2[0x2]; s16 m4; } Rec_temp_v0_2;
typedef struct { u16 m0; u16 m2; } Rec_var_s2;
typedef struct { s16 m0; s16 m2; } Rec_temp_v1;
typedef struct { char pad0[0x4]; u8 m4; u8 m5; u8 m6; s8 m7; } Rec_temp_v1_2;
typedef struct { char pad0[0x7]; s8 m7; } Rec_temp_v0_3;

void func_8026CB74(void *arg0, s32 arg1_in, f32 arg2, f32 arg3, f32 arg4) {
  s32 arg1;
    u32 raw;
    u32 highBit;
    s32 sp10;
    s32 sp14;
    f32 temp_fs0, temp_fs0_2, temp_fs0f, temp_fs0f_2;
    f32 temp_fs1, temp_fs2, temp_fs2f, temp_fs3, temp_fs3f;
    f32 temp_fs4, temp_fs4f, temp_fs5f;
    f32 temp_fv0, temp_fv0_2, temp_fv0f_2;
    s32 temp_s1, var_v1_2, var_v1_3;
    char *var_s3;
    s32 temp_fp, temp_s0;
    s32 temp_s5;
    u32 var_s4;
    void *temp_v0, *temp_v0_2, *temp_v0_3, *temp_v1, *temp_v1_2, *var_s2;
    s8 *temp;
  arg1 = arg1_in;

    temp_v0 = ((Rec_arg0 *) arg0)->m64;
    var_s3 = ((Rec_temp_v0 *) temp_v0)->m20;
    temp_fp = ((Rec_temp_v0 *) temp_v0)->m36;
    var_s4 = 0;
    sp10 = ((Rec_temp_v0 *) temp_v0)->m18;
    sp14 = ((Rec_temp_v0 *) temp_v0)->m24;
    temp_s1 = ((Rec_temp_v0 *) temp_v0)->m28;
    if (temp_fp != 0) {
        highBit = 0x80000000;
        var_s2 = var_s3 + 2;
        temp_fs4 = *(f32 *)0x20E4A4;
        temp_fs5f = *(f32 *)0x20E4AC;
        temp_fs4f = (arg4 * *(f32 *)0x20E4A0) + *(f32 *)0x20E4A8;
        loop_0: {
            temp_v0_2 = (*(u16 *)var_s3 * 6) + sp10;
            temp_fs2f = (f32) ((Rec_temp_v0_2 *) temp_v0_2)->m0;
            temp_fs3f = (f32) ((Rec_temp_v0_2 *) temp_v0_2)->m4;
            temp_s0 = ((Rec_var_s2 *) var_s2)->m2;
            temp_s5 = ((Rec_var_s2 *) var_s2)->m0;
            temp_fs3 = -sqrtf((temp_fs2f * temp_fs2f) + (temp_fs3f * temp_fs3f));
            {
            Rec_temp_v1_2 *color2, *color3, *color = (Rec_temp_v1_2 *)(temp_s0 * 8 + temp_s1);
            { if (!(temp_fs4 <= temp_fs4f)) {
                raw = (s32)temp_fs4f;
            } else {
                raw = (s32)(temp_fs4f - temp_fs4);
                raw |= highBit;
            }
            do { 
            temp_fv0 = (arg4 * *(f32 *)0x20E4B0) + *(f32 *)0x20E4B4;
            color->m4 = raw;
            color2 = (Rec_temp_v1_2 *)(temp_s0 * 8 + temp_s1);
            if (!(temp_fs4 <= temp_fv0)) {
                raw = (s32)temp_fv0;
            } else {
                raw = (s32)(temp_fv0 - temp_fs4);
                raw |= highBit;
            }
            temp_fv0_2 = arg4 * *(f32 *)0x20E4B8;

            color2->m5 = raw; } while (0);
            color3 = (Rec_temp_v1_2 *)(temp_s0 * 8 + temp_s1);
            if (!(temp_fs4 <= temp_fv0_2)) {
                raw = (s32)temp_fv0_2;
            } else {
                raw = (s32)(temp_fv0_2 - temp_fs4);
                raw |= highBit;
            }
            do { temp_fv0_2 = arg3 + arg2;
 temp_fv0_2 = temp_fv0_2 * (*(f32 *)0x20E4BC);

            color3->m6 = raw;
            temp_fs0f = arg4 + *(f32 *)0x20E4C0; } while (0); }
            }
            temp_fs0 = func_80113BE0(temp_fv0_2) * temp_fs5f;
            temp_fs2 = *(f32 *)0x20E4C4 - arg4;
            temp_fs0 = temp_fs0f * (temp_fs0 * temp_fs2 + *(f32 *)0x20E4C8) * *(f32 *)0x20E4CC;
            temp_fs1 = (temp_fs3 + arg3 + arg2) * *(f32 *)0x20E4D0;
            temp_fs0 = temp_fs2f * temp_fs0;
            temp_fs0 += func_80113BE0(temp_fs1) * temp_fs5f;
            do { temp_fs0f = temp_fs3f * (temp_fs0f * ((-func_801132A0(temp_fv0_2) * temp_fs5f) + *(f32 *)0x20E4D4) * *(f32 *)0x20E4D8); } while (0);
            temp_fv0 = func_80113BE0(temp_fs1) * temp_fs5f;
            temp_fs5f = *(f32 *)0x20E4DC;
            temp_fs0 *= temp_fs5f;
            temp_fs0f = (temp_fs0f + temp_fv0 * temp_fs2) * temp_fs5f;
            var_v1_3 = temp_s5 * 4;
            temp_v1 = var_v1_3 + sp14;
            ((Rec_temp_v1 *) temp_v1)->m0 = (s16) (s32) temp_fs0;
            ((Rec_temp_v1 *) temp_v1)->m2 = (s16) (s32) temp_fs0f;
            if ((*(f32 *)0x20E4E0 < temp_fs3) && (temp_fs3 < *(f32 *)0x20E4E4)) {
{
                raw = (temp_s0 + (temp_s0 * 7)); temp_v1_2 = raw + temp_s1;
                ((Rec_temp_v1_2 *) temp_v1_2)->m7 = arg1;
                ((Rec_temp_v1_2 *) temp_v1_2)->m4 = 0xFF;
                loop_goto_1:
                {
 ((Rec_temp_v1_2 *) temp_v1_2)->m5 = 0xFF; ((Rec_temp_v1_2 *) temp_v1_2)->m6 = 0xFF;
                }
                if (0)
                {
                    goto loop_goto_1;
                }
}
} else {
                do { temp_fv0f_2 = (f32) (arg1 & 0xFF); } while (0);
                temp_fs0f = temp_fv0f_2;
                temp_fs0f -= (-temp_fs3 * temp_fv0f_2 * *(f32 *)0x20E4E8);
                temp_v0_3 = (temp_s0 * 8) + temp_s1;
                {
                    u32 alpha;
                    if (!(temp_fs4 <= temp_fs0f)) {
                        alpha = (s32)temp_fs0f;
                    } else {
                        alpha = (s32)(temp_fs0f - temp_fs4);
                        alpha |= highBit;
                    }
                    ((Rec_temp_v0_3 *)temp_v0_3)->m7 = alpha;
                }
            }
            var_s2 += 6;
        } { var_s4 += 1; var_s3 += 6; if (var_s4 < temp_fp) { goto loop_0; } }
    }
}
