typedef struct { u8 r, g, b, a; } Color;
typedef struct { u8 pad00[0x20]; Color color; } Style;
typedef struct { u8 pad00[0x28]; Style **style; u8 pad2C[0xC]; s16 id; } Item;
extern void draw_text(void *, s32, s16, s16, s32, Color, f32, f32);
extern f32 get_menu_alpha(void *, s16);
extern void get_menu_scale(void *, s16, f32 *, f32 *);
extern s32 get_action_button_text(s32);
extern u8 menuFont[];
extern s32 gActionLabels[][6];
extern s32 D_80046500[];
extern s32 D_80046518[];
extern s32 D_80046530[];
extern s32 D_80046548[];
extern u16 gActionButtonMap[];
extern u8 gEffectState[];

void draw_controls_menu(Item *arg0) {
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
    draw_text(menuFont, D_80046500[gEffectState[0x8E]], x, y, 2, color, sx, sy);
    draw_text(menuFont, D_80046518[gEffectState[0x8E]], x, y, 0, color, sx, sy);
    y += menuFont[0] & 0x7F;
    for (i = 0, p = gActionButtonMap; i < 15; i++, p++) {
        if (*p != 0) {
            draw_text(menuFont, gActionLabels[i][gEffectState[0x8E]], x, y, 2, color, sx, sy);
            draw_text(menuFont, get_action_button_text(*p), x, y, 0, color, sx, sy);
            y += menuFont[0] & 0x7F;
        }
    }
    draw_text(menuFont, D_80046530[gEffectState[0x8E]], x, y, 2, color, sx, sy);
    draw_text(menuFont, D_80046548[gEffectState[0x8E]], x, y, 0, color, sx, sy);
}
