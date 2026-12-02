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
/* machine draft (m2c) for gcc-2.8.1-pm -G0 -mips3 -mgp32 -mfp32 -O1, tried by autopilot */

s32 func_80114D60();
s32 func_80115120();
s32 func_802DED94();
s32 osGetCount();

typedef struct { unsigned char pad_0[4]; int field_4; int field_8; unsigned char pad_C[89]; unsigned char field_65; } __repair_record_arg0;
s32 func_802DE330(void *arg0, void *arg1, u8 *arg2) {
  u32 guard_value;
    u8 sp18;
    u8 sp38;
    s32 temp_copy;
    s32 temp_copy1;
    u16 sp58[4];
    s32 temp_v0;
    s32 var_s0;
    s32 var_s0_2;
    
s32 __repair_phase_var_s0_3;
    
    s32 var_v0;
s32 __repair_phase_var_v0;
    char *var_s1_2;
    u16 temp_v1;
    u32 var_a0;
    u8 *var_v0_2;
    u8 *var_v0_3;
    u8 *var_v0_4;
    u8 *var_v0_5;
    u8 var_s1;
    s32 temp;
    s32 temp2;

    /*__repair_loop_weight*/do {do {do { var_s1 = 0; } while (0);} while (0);} while (0);
    if ((((__repair_record_arg0*)arg0)->field_65 == 0) || (((__repair_record_arg0*)arg0)->field_65 = 0U, var_v0 = func_802DED94(), (var_v0 == 0))) {
        M2C_FIELD(arg2, s32 *, 0) = -1;
        
        M2C_FIELD(arg2, s32 *, 4) = osGetCount();
        M2C_FIELD(arg2, s32 *, 8) = (s32) M2C_FIELD(arg1, s32 *, 8);
        M2C_FIELD(arg2, s32 *, 0xC) = (s32) M2C_FIELD(arg1, s32 *, 0xC);
        temp_copy1 = (s32) M2C_FIELD(arg1, s32 *, 0x10);
        __repair_phase_var_s0_3 = (s32) M2C_FIELD(arg1, s32 *, 0x14);
        M2C_FIELD(arg2, s32 *, 0x10) = temp_copy1;
        M2C_FIELD(arg2, s32 *, 0x14) = __repair_phase_var_s0_3;
        for (;;) {
            ((__repair_record_arg0*)arg0)->field_65 = var_s1;
            var_v0 = func_802DED94(arg0);
            if (var_v0 == 0) {
                var_v0 = func_80114D60(((__repair_record_arg0*)arg0)->field_4, ((__repair_record_arg0*)arg0)->field_8, 0, &sp18);
                if (var_v0 == 0) {
                    var_s0 = 1;
                    sp18 = var_s1 | 0x80;
                    var_v0_2 = &sp18 + 1;
                    do { {
                        var_s0 += 1;
                        *var_v0_2 = ~*var_v0_2;
                        var_v0_2 = &(&sp18)[var_s0];
                    }
} while (var_s0 < 0x20);
                    var_v0 = func_80115120(((__repair_record_arg0*)arg0)->field_4, ((__repair_record_arg0*)arg0)->field_8, 0U, &sp18, 0);
                    if (var_v0 == 0) {
                        var_s0_2 = 0;
                        var_v0 = func_80114D60(((__repair_record_arg0*)arg0)->field_4, ((__repair_record_arg0*)arg0)->field_8, 0, &sp38);
                        if (var_v0 == 0) {
                            var_v0_3 = &sp38;
loop_10:
                            if (*var_v0_3 == (&sp18)[var_s0_2]) {
                                var_s0_2 += 1;
                                var_v0_3 = &(&sp38)[var_s0_2];
                                if (var_s0_2 >= 0x20) {

                                } else {
                                    goto loop_10;
                                }
                            }
                            if (var_s0_2 == 0x20) {
                                temp = (s32) var_s1;
                                if (temp > 0) {
                                    ((__repair_record_arg0*)arg0)->field_65 = 0U;
                                    var_v0 = func_802DED94(arg0);
                                    if (var_v0 == 0) {
                                        var_v0 = func_80114D60(((__repair_record_arg0*)arg0)->field_4, ((__repair_record_arg0*)arg0)->field_8, 0, &sp18);
                                        if (var_v0 == 0) {
                                            if (sp18 == 0x80) {
                                                goto block_18;
                                            }
                                            goto block_19;
                                        }
                                    }
                                    /* Duplicate return node #32. Try simplifying control flow for better match */
                                    return var_v0;
                                }
block_18:
                                var_s1 += 1;
                                temp2 = (s32) var_s1;
                                if (temp2 >= 0x3E) {
                                    goto block_19;
                                }
                                continue;
                            }
block_19:
                            ((__repair_record_arg0*)arg0)->field_65 = 0U;
                            var_v0 = func_802DED94(arg0);
                            if (var_v0 == 0) {
                                M2C_FIELD(arg2, u8 *, 0x1A) = var_s1;
                                do { do { M2C_FIELD(arg2, s16 *, 0x18) = (s16) (((s32) var_s1 > 0) | (M2C_FIELD(arg1, u16 *, 0x18) & 0xFFFE)); } while (0); } while (0);
                                var_a0 = 0;
                                M2C_FIELD(arg2, u16 *, 0x1E) = 0U;
                                M2C_FIELD(arg2, u16 *, 0x1C) = 0U;
                                do { do { M2C_FIELD(arg2, u8 *, 0x1B) = (u8) M2C_FIELD(arg1, u8 *, 0x1B); } while (0); } while (0);
                                var_v0_4 = arg2;
                                do {
                                    temp_v1 = *var_v0_4;
                                    var_a0 += 2;
                                    M2C_FIELD(arg2, u16 *, 0x1C) += temp_v1;
                                    M2C_FIELD(arg2, u16 *, 0x1E) += ~temp_v1;
                                    var_v0_4 = arg2 + var_a0;
                                } while (var_a0 < 0x1CU);
                                var_s0 = 0;
                                var_s1_2 = sp58;
                                sp58[0] = 1;
                                sp58[1] = 3;
                                sp58[2] = 4;
                                sp58[3] = 6;
loop_23:
                                var_v0 = func_80115120(((__repair_record_arg0*)arg0)->field_4, ((__repair_record_arg0*)arg0)->field_8, *(u16 *)var_s1_2, arg2, 1);
                                var_s0 += 1;
                                if (var_v0 == 0) {
                                    var_s1_2 += 2;
                                    if (var_s0 >= 4) {
                                        s32 var_s0_a1;
                                        var_s0_a1 = 0;
                                        temp_v0 = func_80114D60(((__repair_record_arg0*)arg0)->field_4, ((__repair_record_arg0*)arg0)->field_8, 1, &sp18);
                                        if (temp_v0 != 0) {
                                            return temp_v0;
                                        }
                                        var_v0_5 = &sp18;
var_s0_a1 += 1;
loop_29:
                                        if (*var_v0_5 == arg2[var_s0_a1]) {
                                            var_v0_5 = &(&sp18)[var_s0_a1];
                                            guard_value = (var_s0_a1 >= 0x20);
                                            __repair_phase_var_v0 = 0;
                                            if (guard_value) {
                                                /* Duplicate return node #32. Try simplifying control flow for better match */
                                                return __repair_phase_var_v0;
                                            }
                                            var_s0_a1 += 1; goto loop_29;
                                        }
                                        return 0xA;
                                    }
                                    goto loop_23;
                                }
                                /* Duplicate return node #32. Try simplifying control flow for better match */
                                return var_v0;
                            }
                            /* Duplicate return node #32. Try simplifying control flow for better match */
                            return var_v0;
                        }
                    }
                    /* Duplicate return node #32. Try simplifying control flow for better match */
                    return var_v0;
                }
            }
            break;
        }
        /* Duplicate return node #32. Try simplifying control flow for better match */
        return var_v0;
    }
    return var_v0;
}
