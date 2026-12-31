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

typedef struct MenuPage MenuPage;
typedef struct MenuState MenuState;

struct MenuPage {
    u8 pad00[0x18];
    void (*updateFn)(void *);
    u8 pad1C[8];
    void (*cancelFn)(void);
};

struct MenuState {
    u8 pad00[0x28];
    MenuPage *currentMenu;
    u8 pad2C[4];
    MenuPage *incomingMenu;
    u8 pad34[2];
    u16 flags;
    s16 fadeAlpha;
};

/**
 * Sets the menu page that is fading in (+0x30) and raises the menu flags
 * for the transition (input lock 0x80, transition 8, and 0x400) in the
 * flags word at +0x36. Called from update_menu_navigation when the next
 * page is queued.
 */
void set_incoming_menu_entry(MenuState *menu, MenuPage *incomingMenu) {
    menu->incomingMenu = incomingMenu;
    menu->flags |= 0x488;
}
