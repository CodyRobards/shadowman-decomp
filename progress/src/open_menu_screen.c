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

/* Menu state machine (gMenuState), layout as in advance_menu_state:
 * a stack of ten menus, the current menu at +0x28, the pending (next)
 * menu at +0x30, the stack pointer at +0x34, the state flags at +0x36
 * and the fade alpha at +0x38. The word at +0x2C between cur and next
 * is cleared here; advance_menu_state treats it as padding. */
typedef struct {
    ShadowmanMenuPage *stack[10];
    ShadowmanMenuPage *cur;
    s32 word2C;
    ShadowmanMenuPage *next;
    s16 sp;
    u16 flags;
    s16 alpha;
} OpenMenuState;

void enter_menu(OpenMenuState *, ShadowmanMenuPage *);
ShadowmanMenuItem *resolve_current_menu_item(ShadowmanMenuPage *);
extern OpenMenuState gMenuState;

/**
 * Opens the given menu screen: resolves and caches its current item if
 * it does not have one yet, then makes it the pending next menu with an
 * empty menu stack (sp = 0), no current menu, flags 0x1A0 (the
 * open-next-with-fade-in request advance_menu_state acts on) and alpha
 * reset to 0, and finally calls enter_menu on it.
 */
void open_menu_screen(ShadowmanMenuPage *menu) {
    if (menu->currentItem == NULL) {
        menu->currentItem = resolve_current_menu_item(menu);
    }
    gMenuState.sp = 0;
    gMenuState.next = menu;
    gMenuState.cur = NULL;
    gMenuState.word2C = 0;
    gMenuState.flags = 0x1A0;
    gMenuState.alpha = 0;
    enter_menu(&gMenuState, menu);
}
