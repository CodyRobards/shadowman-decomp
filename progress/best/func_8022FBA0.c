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

s32 func_8022F8B4();
s32 func_802300F8();
extern s32 D_80052764;
extern void *D_80059870;

void func_8022FBA0(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 var_a3;
    u16 temp_v1_3;
    u32 temp_v1;
    u32 temp_v1_2;
    u32 var_a0;
    u32 var_a0_2;
    u32 var_a2;
    void *var_a1;
    void *var_s0;

    var_a3 = arg3;
    var_a1 = D_80059870;
    var_s0 = NULL;
    var_a2 = D_80052764 + 0x1869F;
    if (!(arg0 & 0xFF)) {
        var_a0 = 0;
        var_a3 = 2;
        do {
            var_a0 += 1;
            if ((M2C_FIELD(var_a1, s32 *, 4) & 3) == 2) {
                temp_v1 = M2C_FIELD(var_a1, u32 *, 0x1C);
                if (temp_v1 < var_a2) {
                    var_a2 = temp_v1;
                    var_s0 = var_a1;
                }
            }
            var_a1 += 0x20;
        } while (var_a0 < 0x76CU);
    } else {
        var_a0_2 = 0;
        do {
            var_a0_2 += 1;
            if (M2C_FIELD(var_a1, u16 *, 6) & 2) {
                temp_v1_2 = M2C_FIELD(var_a1, u32 *, 0x1C);
                if (temp_v1_2 < var_a2) {
                    var_a2 = temp_v1_2;
                    var_s0 = var_a1;
                }
            }
            var_a1 += 0x20;
        } while (var_a0_2 < 0x76CU);
    }
    if (var_s0 != NULL) {
        if ((arg0 & 0xFF) == 1) {
            temp_v1_3 = M2C_FIELD(var_s0, u16 *, 6);
            if (temp_v1_3 & 1) {
                M2C_FIELD(var_s0, u16 *, 6) = (u16) (temp_v1_3 & 0xFFFE);
                func_8022F8B4(var_s0, var_a1, var_a2, var_a3);
                func_802300F8();
                M2C_FIELD(var_s0, u16 *, 6) |= 1;
                return;
            }
        }
        func_8022F8B4(var_s0, var_a1, var_a2, var_a3);
        func_802300F8();
    }
}
