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

s32 __osDisableInt();                               /* extern */
M2C_UNK __osRestoreInt(s32);                        /* extern */
M2C_UNK func_80117370(s32, void *);                 /* extern */
M2C_UNK func_80118020(void);                      /* extern */
extern void *D_800285DC;
extern void *D_800285E0;

void func_80118230(void *arg0) {
    s32 temp_s1;
    void *temp_v0;
    void *var_a0;
    void *var_s0;
    void **__base_D_800285DC;

    

    var_s0 = arg0;
    do
    {
      temp_s1 = __osDisableInt();
    }
    while (0);
    if (var_s0 == NULL) {
        var_s0 = D_800285E0;
    } else if (M2C_FIELD(var_s0, u16 *, 0x10) != 1) {
        do { func_80117370(M2C_FIELD(var_s0, s32 *, 8), var_s0); } while (0);
    }
    var_a0 = (*__base_D_800285DC);
    if ((*__base_D_800285DC) == var_s0) {
        (*__base_D_800285DC) = M2C_FIELD(var_s0, void **, 0xC);
    } else if (M2C_FIELD(var_a0, s32 *, 4) != -1) {
for (;;)
{
        temp_v0 = M2C_FIELD(var_a0, void **, 0xC);
        if (temp_v0 == var_s0) {
            M2C_FIELD(var_a0, void **, 0xC) = (void *) M2C_FIELD(var_s0, void **, 0xC);
        } else {
            var_a0 = temp_v0;
            if (M2C_FIELD(var_a0, s32 *, 4) != -1) {
                continue;
            }
        }
break;
}
    }
    if (var_s0 == D_800285E0) {
        func_80118020();
    }
    do { __osRestoreInt(temp_s1); } while (0);
}
