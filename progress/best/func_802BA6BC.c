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

M2C_UNK func_8023DF7C(M2C_UNK *, M2C_UNK *, M2C_UNK, M2C_UNK, s32, s32); /* extern */
extern s32 D_8002D420;
extern u32 D_800751A8;
extern M2C_UNK D_80075518;
extern M2C_UNK D_80075568;

void func_802BA6BC(void) {
    s32 *__base_D_8002D420;
    M2C_UNK *__base_D_80075568;

    __base_D_80075568 = &D_80075568;
    __base_D_8002D420 = &D_8002D420;
    if (((u32) D_800751A8 >= 3U) && ((((*__base_D_8002D420) & 0x64) == 0x24) || ((*__base_D_8002D420) & 0x800000))) {
        /*__repair_pointer_balance*/if ((unsigned long)__base_D_80075568 & 0x100) {
func_8023DF7C(__base_D_80075568, &D_80075518, 0x32, 0x28, 0x28, 2);
} else {
func_8023DF7C(__base_D_80075568, &D_80075518, 0x32, 0x28, 0x28, 2);
}
    }
}
