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

extern short D_80044EC6;
s32 func_802CBBA8();
extern char D_80044EB0[];
extern void *D_80061A10;
extern s16 D_80075546;

void func_802CBD70(s32 arg0, s32 arg1) {
    s32 sp14;
    f32 sp10;
    char *var_a1;
    f32 temp_ft0;
    f32 temp_ft0f;
    f32 temp_fv1f;
    f32 var_fv0;
    s32 var_a2;
    void *temp_a0;
    void *temp_v0;
    void *temp_v0_2;
    void *temp_v0_3;
    void *temp_v1;
    void *temp_v1_2;

    if (D_80044EC6 != 0) {
        var_a2 = 0;
        if (D_80075546 >= 0x29) {
            func_802CBBA8(arg0, arg1, NULL);
            goto block_3;
        }
    } else {
block_3:
        var_a2 = 0;
    }
    var_a1 = D_80044EB0;
loop_5:
    temp_a0 = (*(s32 **)((s8 *)var_a1 + 0x1C));
    if (temp_a0 != (void *)-1) {
        do { temp_v1 = (*(s32 **)((s8 *)var_a1 + 0x24)); } while (0);
        if (temp_v1 != NULL) {
            temp_v0 = (*(s32 **)((s8 *)var_a1 + 0x20));
            if (temp_v0 != NULL) {
                if ((*(s32 *)((s8 *)temp_v0 + 0x88)) == 0) {
                    var_fv0 = (*(f32 *)((s8 *)((*(s32 *)((s8 *)temp_a0 + 0x1C)) + ((*(u16 *)((s8 *)temp_v1 + 8)) + ((*(u16 *)((s8 *)temp_v1 + 8)) * 0xF))) + 4));
                    D_80061A10 = temp_a0;
                    goto block_12;
                }
                do { temp_v1_2 = (*(s32 *)((s8 *)temp_a0 + 0x1C)) + ((*(u16 *)((s8 *)temp_v1 + 8)) * 0x10); } while (0);
                D_80061A10 = temp_a0;
                if (temp_v1_2 != NULL) {
                    temp_v0_2 = (*(s32 **)((s8 *)var_a1 + 0x20));
                    temp_fv1f = (*(f32 *)((s8 *)temp_v1_2 + 0));
                    temp_ft0f = (*(f32 *)((s8 *)temp_v1_2 + 4));
                    temp_v0_3 = temp_v0_2 + 0x34;
                    temp_ft0 = (*(f32 *)((s8 *)temp_v1_2 + 8));
                    sp10 = (temp_fv1f * (*(f32 *)((s8 *)temp_v0_2 + 0x34))) + (temp_ft0f * (*(f32 *)((s8 *)temp_v0_3 + 4))) + (temp_ft0 * (*(f32 *)((s8 *)temp_v0_3 + 8)));
                    (*(f32 *)((s8 *)&sp10 + 4)) = (f32) ((temp_fv1f * (*(f32 *)((s8 *)temp_v0_3 + 0xC))) + (temp_ft0f * (*(f32 *)((s8 *)temp_v0_3 + 0x10))) + (temp_ft0 * (*(f32 *)((s8 *)temp_v0_3 + 0x14))));
                    (*(f32 *)((s8 *)&sp10 + 8)) = (f32) ((temp_fv1f * (*(f32 *)((s8 *)temp_v0_3 + 0x18))) + (temp_ft0f * (*(f32 *)((s8 *)temp_v0_3 + 0x1C))) + (temp_ft0 * (*(f32 *)((s8 *)temp_v0_3 + 0x20))));
                    var_fv0 = sp14;
block_12:
                    var_a2 += 1;
                    if (var_fv0 < *(f32 *)0x2186E4) {
                        func_802CBBA8(temp_a0, var_a1, var_a2, &sp10);
                        return;
                    }
                    goto block_15;
                }
                goto block_14;
            }
        }
block_14:
        var_a2 += 1;
block_15:
        var_a1 += 0xC;
        if (var_a2 >= 5) {

        } else {
            goto loop_5;
        }
    }
}
