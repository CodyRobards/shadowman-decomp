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

/**
 * Returns the menu fade alpha scale: when the menu state's flags at +0x36 have bit 0x100 set and the
 * fade timer is non-zero, alpha = *(f32*)0x201E14 - fadeTimer * *(f32*)0x201E10 (a fade-out ramp);
 * otherwise the default alpha at *(f32*)0x201E18. The absolute-address float constants are genuine
 * game addresses kept for the match (see get_menu_scale for the neighbouring scale constants).
 */
f32 get_menu_alpha(void *menuState, s16 fadeTimer) {
    if ((M2C_FIELD(menuState, u16 *, 0x36) & 0x100)) {
        if ((fadeTimer != 0)) {
            return *(f32 *)0x201E14 - ((f32) fadeTimer * *(f32 *)0x201E10);
        }
    }
    return *(f32 *)0x201E18;
}

