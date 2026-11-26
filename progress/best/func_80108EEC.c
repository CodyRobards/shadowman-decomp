/* machine draft (m2c) for sn-n64-281 -G0 -mips3 -O2 -mgas -meb -mcpu=VR4300 -mhard-float -mfp64, tried by autopilot */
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

extern short D_80044EC6;
s32 func_80239F50();
extern s32 D_80044E90;
extern char D_80044EB0[];
extern char D_8004DF50[];
extern s32 D_8005E90C;
extern void *D_80061A10;

u8 func_80108EEC(void) {
    s32 sp14;
    s32 sp10;
    s32 *var_s1;
    f32 temp_fv0;
    f32 var_fs0;
    s32 temp_v1;
    s32 var_s3;
    s32 var_v0_2;
    u8 var_s4;
    u8 var_v0;
    void *temp_a0;
    void *temp_a0_2;
    void *temp_a2;
    void *temp_s0;
    void *temp_v1_2;
    void *var_s2;

    D_80044E90 = 0;
    if (D_80044EC6 == 0) {
        return -1U;
    }
    var_s4 = -1U;
    var_s2 = NULL;
    var_fs0 = 0.0f;
    var_s3 = 0;
    var_s1 = D_80044EB0;
loop_3:
    temp_v1_2 = M2C_FIELD(var_s1, s32 **, 0x1C);
    var_v0_2 = var_s4 << 0x10;
    if (temp_v1_2 != (void *)-1) {
        temp_s0 = M2C_FIELD(var_s1, s32 **, 0x24);
        if (temp_s0 != NULL) {
            D_80061A10 = temp_v1_2;
            temp_a0 = M2C_FIELD(temp_v1_2, s32 *, 0x1C) + (M2C_FIELD(temp_s0, u16 *, 8) * 0x10);
            if (temp_a0 != NULL) {
                temp_a2 = M2C_FIELD(var_s1, s32 **, 0x20);
                if (temp_a2 != NULL) {
                    if (M2C_FIELD(temp_a2, s32 *, 0x88) == 0) {
                        temp_fv0 = M2C_FIELD(temp_a0, f32 *, 4);
                        if (temp_fv0 < var_fs0) {
                            var_fs0 = temp_fv0;
                            var_s4 = M2C_FIELD(temp_s0, u8 *, 2);
                            var_s2 = NULL;
                        }
                    } else {
                        func_80239F50(temp_a0, &sp10, temp_a2 + 0x34);
                        if (sp14 < var_fs0) {
                            var_fs0 = sp14;
                            temp_a0_2 = M2C_FIELD(var_s1, s32 **, 0x20);
                            var_s4 = M2C_FIELD(temp_s0, u8 *, 2);
                            var_s2 = NULL;
                            if (M2C_FIELD(temp_a0_2, s32 *, 0x80) != D_8005E90C) {
                                var_s2 = temp_a0_2;
                            }
                        }
                    }
                }
            }
            var_s3 += 1;
            var_s1 += 0xC;
            if (var_s3 >= 5) {
                var_v0_2 = var_s4 << 0x10;
            } else {
                goto loop_3;
            }
        }
    }
    temp_v1 = var_v0_2 >> 0x10;
    var_v0 = -1U;
    if (temp_v1 != -1) {
        if (var_s2 == NULL) {
            return *(s32 *)(temp_v1 + D_8004DF50);
        }
        var_v0 = M2C_FIELD(M2C_FIELD(M2C_FIELD(var_s2, s32 **, 0x88), s32 **, 0xC), u8 *, 0x28);
        /* Duplicate return node #19. Try simplifying control flow for better match */
        return var_v0;
    }
    return var_v0;
}
