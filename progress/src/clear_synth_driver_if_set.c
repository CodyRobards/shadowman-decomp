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

M2C_UNK clear_s32_at_pointer();                            /* extern */
extern s32 gSynthDriver;

void clear_synth_driver_if_set(void) {
    s32 *__base_D_80027410;
    __base_D_80027410 = &gSynthDriver;
    if ((*__base_D_80027410) != 0) {
        clear_s32_at_pointer();
        (*__base_D_80027410) = 0;
    }
}

