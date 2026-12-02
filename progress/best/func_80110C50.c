static __inline__ int __repair_inline(s32 a, s32 b) { return a > b; }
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

extern unsigned char D_8002758B;
extern unsigned int D_8002758C;
/* the jump table's data is not in the project: the switch below is cut where its jump was and its cases are not drafted (import the table's bytes, e.g. memory_regions.json for an overlay, and regenerate) */
void *func_8010EED0();
s32 func_80112120();
extern char D_112530[];
extern char D_1128D4[];
extern char D_112E18[];
extern char D_80027588[];

typedef struct { unsigned char pad_0[4]; void * field_4; unsigned char pad_8[12]; void * field_14; void * field_18; unsigned int field_1C; void * field_20; unsigned char field_24; unsigned char pad_25[3]; void * field_28; } __repair_record_arg0;
s32 func_80110C50(void *arg0, void *arg1, s32 arg2) {
    char *__base_D_80027588;
    f64 temp_f20;
    f64 temp_f2;
    f64 var_f2;
    f64 var_f6;
    s32 temp_a0_2;
    s32 temp_a1;
    short temp_v1_2;
    s32 var_a0;
    s32 var_a1;
    s32 var_a1_2;
    s32 var_s1;
    s32 var_s1_2;
    s32 var_s4;
    u16 var_v0_2;
    u32 temp_v1;
    u8 var_v0;
    void *temp_a0_3;
    void *temp_s0;
    void *temp_v0;
    void *var_a2;
    void *var_v1;

    func_80112120(arg0, 0, D_112E18, 5);
    ((__repair_record_arg0*)arg0)->field_4 = D_112530;
    ((__repair_record_arg0*)arg0)->field_28 = D_1128D4;
    temp_v1 = (*(u8 *)((s8 *)arg1 + 0x1C)) - 1;
    if (temp_v1 < 6U) {
        return (*(s32 *)((s8 *)(temp_v1 * 4) + 0x102180));
    }
    var_s1 = 2;
    ((__repair_record_arg0*)arg0)->field_24 = (u8) D_8002758B;
    ((__repair_record_arg0*)arg0)->field_1C = (u32) D_8002758C;
    ((__repair_record_arg0*)arg0)->field_20 = func_8010EED0(0, 0, arg2, D_8002758B & 0xFF, 0x28);
    temp_v0 = func_8010EED0(0, 0, arg2, ((__repair_record_arg0*)arg0)->field_1C, 2);
    var_a0 = 0;
    ((__repair_record_arg0*)arg0)->field_14 = temp_v0;
    ((__repair_record_arg0*)arg0)->field_18 = temp_v0;
    if (((__repair_record_arg0*)arg0)->field_1C != 0) {
        var_v0_2 = 0;
        loop_goto_1:
        {
            var_a0 += 1;
            *(s16 *)((var_v0_2 * 2) + ((__repair_record_arg0*)arg0)->field_14) = 0;
            var_v0_2 = var_a0;
        }
        if ((u32) (var_a0 & 0xFFFF) < (u32) ((__repair_record_arg0*)arg0)->field_1C)
        {
            goto loop_goto_1;
        }
    }
    var_v0 = ((__repair_record_arg0*)arg0)->field_24;
    var_s4 = 0;
    if (var_v0 != 0) {
        temp_f20 = *(f64 *)0x102198;
        var_v0 = 0 & 0xFFFF;
        __repair_rows: {
            temp_a1 = var_s1 + 1;
            temp_s0 = ((__repair_record_arg0*)arg0)->field_20 + (var_v0 * 0x28);
            __base_D_80027588 = D_80027588;
            var_s1 &= 0xFFFF;
            (*(s32 *)((s8 *)temp_s0 + 0)) = (s32) *(s32 *)(((var_s1) * 4) + __base_D_80027588);
            (*(s32 *)((s8 *)temp_s0 + 4)) = (s32) *(s32 *)(((temp_a1 & 0xFFFF) * 4) + __base_D_80027588);
            (*(u16 *)((s8 *)temp_s0 + 0xA)) = (u16) (*(u16 *)((s8 *)((((temp_a1 + 1) & 0xFFFF) * 4) + __base_D_80027588) + 2));
            (*(u16 *)((s8 *)temp_s0 + 8)) = (u16) (*(u16 *)((s8 *)((((temp_a1 + 2) & 0xFFFF) * 4) + __base_D_80027588) + 2));
            temp_v1 = temp_a1 + 4;
            (*(u16 *)((s8 *)temp_s0 + 0xC)) = (u16) (*(u16 *)((s8 *)((((temp_a1 + 3) & 0xFFFF) * 4) + __base_D_80027588) + 2));
            if (*(s32 *)(((temp_v1 & 0xFFFF) * 4) + __base_D_80027588) != 0) {
                temp_a0_2 = (*(s32 *)((s8 *)temp_s0 + 4)) - (*(s32 *)((s8 *)temp_s0 + 0));
                var_f2 = (f64) temp_a0_2;
                (*(f32 *)((s8 *)temp_s0 + 0x10)) = (f32) ((2.0f * (*(f32 *)(s32 *)(((temp_v1 & 0xFFFF) * 4) + __base_D_80027588) * *(f32 *)0x1021A0)) / (f32) (*(s32 *)((s8 *)arg1 + 0x18)));{ s32 __repair_value; __repair_value = temp_a1 + 6; var_s1_2 = __repair_value; }
                if (__repair_inline(0, temp_a0_2)) {
                    var_f2 += *(f64 *)0x1021A8;
                }
                (*(s32 *)((s8 *)temp_s0 + 0x18)) = 0;
                (*(f32 *)((s8 *)temp_s0 + 0x14)) = *(f32 *)(f32 *)0x1021B4;
                (*(f32 *)((s8 *)temp_s0 + 0x1C)) = (f32) (*(f32 *)(s32 *)((((temp_a1 + 5) & 0xFFFF) * 4) + __base_D_80027588) * ((f32) var_f2 * *(f32 *)0x1021B0));
                (*(s32 **)((s8 *)temp_s0 + 0x24)) = func_8010EED0(0, 0, arg2, 1U, 0x34);
                (*(s32 **)((s8 *)(*(s32 **)((s8 *)temp_s0 + 0x24)) + 0x14)) = func_8010EED0(0, 0, arg2, 1U, 0x20);
                (*(s32 *)((s8 *)(*(s32 **)((s8 *)temp_s0 + 0x24)) + 0x20)) = 0;
                (*(s32 *)((s8 *)(*(s32 **)((s8 *)temp_s0 + 0x24)) + 0x24)) = 1;
            } else {
                (*(s32 **)((s8 *)temp_s0 + 0x24)) = NULL;
                var_s1_2 = temp_a1 + 6;
            }
            if (*(s32 *)(((var_s1_2 & 0xFFFF) * 4) + __base_D_80027588) != 0) {
                s32 var_s1;
                (*(s32 **)((s8 *)temp_s0 + 0x20)) = func_8010EED0(0, 0, arg2, 1U, 0x30);
                var_a1 = 7;
                (*(s32 **)((s8 *)(*(s32 **)((s8 *)temp_s0 + 0x20)) + 0x28)) = func_8010EED0(0, 0, arg2, 1U, 8);
                var_s1 = var_s1_2 + 1;
                do { (*(u16 *)((s8 *)(*(s32 **)((s8 *)temp_s0 + 0x20)) + 0)) = (u16) (*(u16 *)((s8 *)(((var_s1_2 & 0xFFFF) * 4) + __base_D_80027588) + 2)); } while (0);
                temp_a0_3 = (*(s32 **)((s8 *)temp_s0 + 0x20));
                var_a2 = temp_a0_3 + 0xE;
                (*(s32 *)((s8 *)temp_a0_3 + 0x2C)) = 1;
                temp_v1_2 = (s16) (*(u16 *)((s8 *)temp_a0_3 + 0)) >> 1;
                (*(s16 *)((s8 *)temp_a0_3 + 2)) = (s16) (0x4000 - temp_v1_2);
                do {
                    (*(s16 *)((s8 *)var_a2 + 8)) = 0;
                    var_a1 -= 1;
                    var_a2 -= 2;
                } while (var_a1 >= 0);
                var_f6 = (f64) (s16) temp_v1_2 * *(f64 *)0x1021B8;
                var_a1_2 = 9;
                var_v1 = temp_a0_3 + 0x12;
                (*(s16 *)((s8 *)temp_a0_3 + 0x18)) = (s16) temp_v1_2;
                temp_f2 = var_f6;
                do {
                    var_f6 *= temp_f2;
                    var_a1_2 += 1;
                    (*(s16 *)((s8 *)var_v1 + 8)) = (s16) (s32) (var_f6 * temp_f20);
                    var_v1 += 2;
                } while (__repair_inline(0x10, var_a1_2));
                var_s4 += 1;
            } else {
                (*(s32 **)((s8 *)temp_s0 + 0x20)) = NULL;
                var_s1 = var_s1_2 + 1;
                var_s4 += 1;
            }
            var_v0 = var_s4 & 0xFFFF;
        }
if ((u32) (var_s4 & 0xFFFF) < (u8) ((__repair_record_arg0*)arg0)->field_24) goto __repair_rows;
    }
    return (s32) var_v0;
}
