typedef struct { u8 r, g, b, a; } Color;
typedef struct { u8 pad00[0x20]; Color color; } Style;
typedef struct { u8 pad00[0x28]; Style **style; u8 pad2C[0xC]; s16 id; } Item;
extern void func_80221CE8(void *, s32, s16, s16, s32, Color, f32, f32);
extern f32 get_menu_alpha(void *, s16);
extern void get_menu_scale(void *, s16, f32 *, f32 *);
extern s32 func_802DB2C4(s32);
extern u8 menuFont[];
extern s32 D_80046398[][6];
extern s32 D_80046500[];
extern s32 D_80046518[];
extern s32 D_80046530[];
extern s32 D_80046548[];
extern u16 gActionButtonMap[];
extern u8 gEffectState[];

void func_802DB324(Item *arg0) {
    Color color;
    f32 sx;
    f32 sy;
    s32 x;
    s16 y;
    u32 i;
    u16 *p;

    color = (*arg0->style)->color;
    get_menu_scale(arg0, arg0->id, &sx, &sy);
    color.a = (u32)(get_menu_alpha(arg0, arg0->id) * 255.0f);
    x = 0x64;
    y = 0x37;
    func_80221CE8(menuFont, D_80046500[gEffectState[0x8E]], x, y, 2, color, sx, sy);
    func_80221CE8(menuFont, D_80046518[gEffectState[0x8E]], x, y, 0, color, sx, sy);
    y += menuFont[0] & 0x7F;
    for (i = 0, p = gActionButtonMap; i < 15; i++, p++) {
        if (*p != 0) {
            func_80221CE8(menuFont, D_80046398[i][gEffectState[0x8E]], x, y, 2, color, sx, sy);
            func_80221CE8(menuFont, func_802DB2C4(*p), x, y, 0, color, sx, sy);
            y += menuFont[0] & 0x7F;
        }
    }
    func_80221CE8(menuFont, D_80046530[gEffectState[0x8E]], x, y, 2, color, sx, sy);
    func_80221CE8(menuFont, D_80046548[gEffectState[0x8E]], x, y, 0, color, sx, sy);
}
