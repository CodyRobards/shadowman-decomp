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

M2C_UNK func_80106A90(void);                    /* extern */
u64 func_801168A0();                        /* extern */
M2C_UNK func_801171A0(void *, u32 *);               /* extern */
u64 func_8011D5C0(s32, s32, M2C_UNK, M2C_UNK);      /* extern */
extern M2C_UNK D_107B60;
extern s32 D_8001E460;
extern u32 D_8001E464;

typedef struct { unsigned char pad_0[18]; short field_12; int field_14; unsigned char pad_18[32]; int field_38; int field_3C; unsigned char pad_40[224]; int field_120; unsigned char pad_124[8]; int field_12C; } __repair_record_arg0;
void func_80106B30(void *arg0) {
    s32 temp_a0_2;
    s32 temp_a1;
    u32 temp_a0;
    u32 temp_v1_2;
    u64 temp_ret;
    u64 temp_ret_2;

    temp_ret = func_801168A0();
    temp_a0 = (u32) func_8011D5C0((temp_ret << 6) | (((u32)((u32) temp_ret)) >> 0x1A), ((u32)((u32) temp_ret)) << 6, 0, 0xBB8) - D_8001E464;
    temp_v1_2 = temp_a0 > 0x2DC6C0U;
    if (temp_v1_2 != 0) {
        D_8001E460 = 0;
    } else {
        D_8001E460 += 1;
    }
    if (((__repair_record_arg0*)arg0)->field_14 == 1) {
        M2C_FIELD(arg0, M2C_UNK **, 0x11C) = &D_107B60;
        ((__repair_record_arg0*)arg0)->field_120 = 0;
        ((__repair_record_arg0*)arg0)->field_12C = 0;
        ((__repair_record_arg0*)arg0)->field_12 = 2;
        temp_a0_2 = (s32) D_8001E460 >> 0x1F;
        ((__repair_record_arg0*)arg0)->field_38 = temp_a0_2;
        ((__repair_record_arg0*)arg0)->field_3C = (s32) D_8001E460;
        temp_ret_2 = func_801168A0(temp_a0_2, D_8001E460);
        temp_v1_2 = (u32) temp_ret_2;
        D_8001E464 = (u32) func_8011D5C0((temp_ret_2 << 6) | (temp_v1_2 >> 0x1A), temp_v1_2 << 6, 0, 0xBB8);
        func_801171A0(arg0, &D_8001E464);
        return;
    }
    func_80106A90();
}
