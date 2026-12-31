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

extern s32 (*gMenuSpriteEnterCallback)(s32);

/**
 * Run a menu page's enter hooks when it becomes the current menu: call the
 * page's enter callback at +0x1C with no arguments if set, then call the
 * asset-relocated sprite-list enter callback (copied from the menu asset's
 * reloc bases into gMenuSpriteEnterCallback) with the page's sprite list
 * at +0x0C if set. The menuState argument is passed by callers but unused
 * here. Mirror of exit_menu.
 */
void enter_menu(s32 menuState, void *menu) {
    s32 (*enterCallback)();

    if (menu != NULL) {
        enterCallback = M2C_FIELD(menu, s32 (**)(), 0x1C);
        if (enterCallback != NULL) {
            enterCallback();
        }
        if (gMenuSpriteEnterCallback != NULL) {
            gMenuSpriteEnterCallback(M2C_FIELD(menu, s32 *, 0xC));
        }
    }
}
