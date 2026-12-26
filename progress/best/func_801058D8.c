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

/* a branch below leaves the function (its target is before or after what the project filed as this function): it is drafted as a return, so check where this function really starts and ends */
void func_801058D8(s32 arg0, void *arg1, s32 arg2, void *arg3) {
    u8 dead_count = 0;
    s32 unset_v0;
    s32 unset_t3;
    s32 temp_a0;
    s32 temp_a0_2;
    
s32 __repair_phase_temp_v0;
    s32 var_t0;
    
    u32 temp_a1;
    void *temp_v0_2;
    void *temp_v0_4;

    if (unset_v0 == 0) {
        return;
    }
    if ((M2C_FIELD(arg3, u32 *, 0x10) & ((1 << unset_v0) - 1)) != M2C_FIELD(arg1, s32 *, 8)) {
        return;
    }
    unset_v0 = M2C_FIELD(arg1, u8 *, 0xD);
    unset_v0 = unset_v0 - 1;
    var_t0 = unset_v0;
    if ((unset_v0 & 0xFF) != 0xFF) {
        do {
            if (M2C_FIELD(arg3, u8 *, 0) == 0) {
                temp_v0_2 = M2C_FIELD(arg3, s32 **, 4);
                M2C_FIELD(arg3, u8 *, 0) = 0x10U;
                {
                  __typeof__(((u32) ((M2C_FIELD(temp_v0_2, u8 *, 3) << 0x18) + (M2C_FIELD(temp_v0_2, u8 *, 2) << 0x10) + (M2C_FIELD(temp_v0_2, u8 *, 1) << 8) + M2C_FIELD(temp_v0_2, u8 *, 0))) + 0) callArg = (u32) ((M2C_FIELD(temp_v0_2, u8 *, 3) << 0x18) + (M2C_FIELD(temp_v0_2, u8 *, 2) << 0x10) + (M2C_FIELD(temp_v0_2, u8 *, 1) << 8) + M2C_FIELD(temp_v0_2, u8 *, 0));
                  M2C_FIELD(arg3, s32 **, 4) = (void *) (temp_v0_2 + 2);
                  M2C_FIELD(arg3, u32 *, 0x10) = callArg;
                }
            }
            temp_a0 = var_t0 - 1;
            var_t0 = temp_a0;
            M2C_FIELD(arg3, u32 *, 0x10) = (u32) ((u32) M2C_FIELD(arg3, u32 *, 0x10) >> 1);
            M2C_FIELD(arg3, u8 *, 0) -= 1;
        } while ((temp_a0 & 0xFF) != 0xFF);
    }
    if ((u32) (unset_t3 & 0xFF) < 2U) {
        return;
    }
    __repair_phase_temp_v0 = unset_t3 - 2;
    if ((__repair_phase_temp_v0 & 0xFF) != 0xFF) {
        s32 unset_t3_a1;
        __repair_phase_temp_v0 = __repair_phase_temp_v0;
        do {
            if (M2C_FIELD(arg3, u8 *, 0) == 0) {
                temp_v0_4 = M2C_FIELD(arg3, s32 **, 4);
                M2C_FIELD(arg3, u8 *, 0) = 0x10U;
                M2C_FIELD(arg3, s32 **, 4) = (void *) (temp_v0_4 + 2);
                M2C_FIELD(arg3, u32 *, 0x10) = (u32) (M2C_FIELD(temp_v0_4, u8 *, 0) + ((M2C_FIELD(temp_v0_4, u8 *, 3) << 0x18) + (M2C_FIELD(temp_v0_4, u8 *, 2) << 0x10) + (M2C_FIELD(temp_v0_4, u8 *, 1) << 8)));
            }
            temp_a1 = M2C_FIELD(arg3, u32 *, 0x10);
            if (temp_a1 & 1) {
                dead_count = (dead_count + 1) & 7;
            }
            temp_a0_2 = __repair_phase_temp_v0 - 1;
            __repair_phase_temp_v0 = temp_a0_2;
            M2C_FIELD(arg3, u32 *, 0x10) = (u32) (temp_a1 >> 1);
            M2C_FIELD(arg3, u8 *, 0) -= 1;
        } while ((temp_a0_2 & 0xFF) != 0xFF);
    }
}
