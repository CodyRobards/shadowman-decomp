/* machine draft (m2c) for gcc-2.7.2-kmc -G0 -mips3 -mgp32 -mfp32 -O2, tried by autopilot */
#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))
#define M2C_ERROR(desc) (0)
#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif

s32 func_8024E364(f32, f32, f32, f32);         /* extern */
extern s32 D_20308C;
extern s32 D_24E640;
extern s32 D_8002D424;
extern f32 D_80045440;
extern s32 D_800752D0[];
extern s32 D_80075568;
extern s32 D_8007BE00;
extern u8 D_8007DB9B;

void func_8024E434(void *arg0) {
    s32 *__base_D_80075568;
    f32 sp10[3];
    f32 sp20[3];
    f32 temp_ft0;
    f32 temp_ft0f;
    f32 temp_ft1;
    f32 temp_ft3;
    f32 temp_fv0;
    f32 temp_fv0_2;
    f32 temp_fv0_3;
    f32 temp_fv0_4;
    f32 temp_fv0f;
    f32 temp_fv1;
    f32 temp_fv1_2;
    f32 temp_fv1f;
    void *temp_s0;
    void *temp_v0;
    s32 *__base_D_20308C;


    if (D_8002D424 & 0x400) {
        do { __base_D_20308C = &D_20308C; } while (0);
        if ((D_8007DB9B == 0) && (D_800752D0[0] == 0)) {
            do { sp10[0] = (*(f32 *)((s8 *)__base_D_20308C + 0)); } while (0);
            do { sp10[1] = (*(f32 *)((s8 *)__base_D_20308C + 4)); } while (0);
            do { sp10[2] = (*(f32 *)((s8 *)__base_D_20308C + 8)); } while (0);
            if (D_80045440 == *(f32 *)0x203098) {
                temp_s0 = (*(void **)((s8 *)arg0 + 8));
                __base_D_80075568 = &D_80075568;
                temp_fv0f = (*(f32 *)((s8 *)temp_s0 + 0x24)) - (*(f32 *)((s8 *)__base_D_80075568 + 0x24));
                temp_fv1 = (*(f32 *)((s8 *)temp_s0 + 0x28)) - (*(f32 *)((s8 *)__base_D_80075568 + 0x28));
                temp_fv0 = (*(f32 *)((s8 *)temp_s0 + 0x2C)) - (*(f32 *)((s8 *)__base_D_80075568 + 0x2C));
                temp_ft3 = ((temp_fv0 * temp_fv0) + (temp_fv1 * temp_fv1)) + ((temp_fv0f * temp_fv0f));
                do { temp_v0 = temp_s0 + 0x34; } while (0);
                if (temp_ft3 < *(f32 *)0x20309C) {
                    temp_ft1 = (*(f32 *)((s8 *)sp10 + 4));
                    temp_ft0f = (*(volatile f32 *)((s8 *)sp10 + 8));
                    do { temp_fv1f = (sp10[0] * (*(f32 *)((s8 *)temp_s0 + 0x34))) + (temp_ft1 * (*(f32 *)((s8 *)temp_v0 + 4))) + (temp_ft0f * (*(f32 *)((s8 *)temp_v0 + 8))); } while (0);
                    sp20[0] = temp_fv1f;
                    do { temp_fv1_2 = (sp10[0] * (*(f32 *)((s8 *)temp_v0 + 0xC))) + (temp_ft1 * (*(f32 *)((s8 *)temp_v0 + 0x10))) + (temp_ft0f * (*(f32 *)((s8 *)temp_v0 + 0x14))); } while (0);
                    sp20[1] = temp_fv1_2;
                    temp_ft0 = (sp10[0] * (*(f32 *)((s8 *)temp_v0 + 0x18))) + (temp_ft1 * (*(f32 *)((s8 *)temp_v0 + 0x1C))) + (temp_ft0f * (*(f32 *)((s8 *)temp_v0 + 0x20)));
                    sp20[2] = temp_ft0;
                    sp10[0] = (*(f32 *)((s8 *)temp_s0 + 0)) + temp_fv1f;
                    sp10[1] = (*(f32 *)((s8 *)temp_s0 + 4)) + temp_fv1_2;
                    sp10[2] = (*(f32 *)((s8 *)temp_s0 + 8)) + temp_ft0;
                    temp_fv0_2 = ((*(f32 *)((s8 *)temp_s0 + 0)) + temp_fv1f) - (*(f32 *)((s8 *)__base_D_80075568 + 0x24));
                    sp10[0] = temp_fv0_2;
                    temp_fv0_3 = ((*(f32 *)((s8 *)temp_s0 + 4)) + temp_fv1_2) - (*(f32 *)((s8 *)__base_D_80075568 + 0x28));
                    sp10[1] = temp_fv0_3;
                    temp_fv0_4 = ((*(f32 *)((s8 *)temp_s0 + 8)) + temp_ft0) - (*(f32 *)((s8 *)__base_D_80075568 + 0x2C));
                    sp10[2] = temp_fv0_4;
                    if (((temp_fv0_2 * temp_fv0_2) + (temp_fv0_3 * temp_fv0_3) + (temp_fv0_4 * temp_fv0_4)) <= *(f32 *)0x2030A0) {
                        func_8024E364(temp_ft3, sp10[0], (*(f32 *)((s8 *)__base_D_20308C + 0)), (*(f32 *)((s8 *)__base_D_20308C + 4)));
                    }
                }
                D_8007BE00 = (s32) (*(s16 *)((s8 *)temp_s0 + 0x7A));
            }
        }
    }
    (*(s32 **)((s8 *)arg0 + 0x10)) = &D_24E640;
}
