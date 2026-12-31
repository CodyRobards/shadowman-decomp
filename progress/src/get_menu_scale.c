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
 * Computes the menu text scale and writes the same value to both scaleX and scaleY. When the menu
 * state's flags at +0x36 have bit 0x100 set and scaleInput is non-zero, the scale is scaleInput
 * multiplied by a ROM constant plus another ROM constant; otherwise it is a fixed ROM default scale.
 * Callers (draw_menu_text, draw_status_screen, etc.) pass the menu state and its +0x38 s16 value.
 */
void get_menu_scale(void *menuState, s16 scaleInput, f32 *scaleX, f32 *scaleY) {
    f32 defaultScale;
    f32 scaledValue;

    if ((M2C_FIELD(menuState, u16 *, 0x36) & 0x100)) {
        if ((scaleInput != 0)) {
            scaledValue = ((f32) scaleInput * *(f32 *)0x201E1C) + *(f32 *)0x201E20;
            *scaleX = scaledValue;
            *scaleY = scaledValue;
            return;
        }
    }
    defaultScale = *(f32 *)0x201E24;
    *scaleY = defaultScale;
    *scaleX = defaultScale;
}

