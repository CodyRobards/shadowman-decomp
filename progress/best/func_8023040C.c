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

M2C_UNK func_8022F7F8(void *);                      /* extern */
M2C_UNK func_8022F8B4(void *);                      /* extern */
M2C_UNK func_802300F8();                            /* extern */
extern u32 D_80000318;
extern void *D_80059870;
extern s32 D_8005987C;

void func_8023040C(s32 arg0) {
    u16 *var_s0;
    u16 temp_v1;
    u32 var_s2;
    void *var_s1;

    var_s1 = D_80059870;
    if ((u32) D_80000318 <= 0x400000U) {
        var_s2 = 0;
        if (!(arg0 & 0xFF)) {
            var_s0 = var_s1 + 6;
            __repair_rows: {
                temp_v1 = *var_s0;
                if (!(temp_v1 & 2)) {
                    var_s2 += 1;
                } else {
                    *var_s0 = temp_v1 & 0xFFFE;
                    func_8022F8B4(var_s1);
                    var_s2 += 1;
                    func_802300F8();
                    *var_s0 |= 1;
                }
                var_s0 += 0x20;
                var_s1 += 0x20;
            }
if (var_s2 < 0x76CU) goto __repair_rows;
            return;
        }
        do {
            if (M2C_FIELD(var_s1, u16 *, 6) & 1) {
                func_8022F7F8(var_s1);
            }
            var_s2 += 1;
            var_s1 += 0x20;
        } while (var_s2 < 0x76CU);
        D_8005987C = 0;
    }
}
