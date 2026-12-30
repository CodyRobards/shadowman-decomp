typedef struct { u8 r, g, b, a; } Color;
typedef struct { u8 pad00[0x20]; Color color; } Style;
typedef struct { u8 pad00[0x28]; Style **style; u8 pad2C[0xC]; s16 id; } Item;
extern void draw_text(void *, s32, s16, s16, s32, Color, f32, f32);
extern f32 get_menu_alpha(void *, s16);
extern void get_menu_scale(void *, s16, f32 *, f32 *);
extern s32 get_action_button_text(s32);
extern u8 menuFont[];
extern s32 gActionLabels[][6];
extern s32 gControlsHeadingLeftText[];
extern s32 gControlsHeadingRightText[];
extern s32 gControlsFooterLeftText[];
extern s32 gControlsFooterRightText[];
extern u16 gActionButtonMap[];
extern u8 gEffectState[];

/**
 * Draws the controls/help menu page: a heading, one line per bound action with its button name, and a
 * footer, all in the menu item's colour and alpha-scaled style, picking the localised strings for the
 * current language.
 */
void draw_controls_menu(Item *menuItem) {
    Color color;
    f32 scaleX;
    f32 scaleY;
    s32 drawX;
    s16 drawY;
    u32 row;
    u16 *buttonCode;

    color = (*menuItem->style)->color;
    get_menu_scale(menuItem, menuItem->id, &scaleX, &scaleY);
    color.a = (u32)(get_menu_alpha(menuItem, menuItem->id) * 255.0f);
    drawX = 0x64;
    drawY = 0x37;
    draw_text(menuFont, gControlsHeadingLeftText[gEffectState[0x8E]], drawX, drawY, 2, color, scaleX, scaleY);
    draw_text(menuFont, gControlsHeadingRightText[gEffectState[0x8E]], drawX, drawY, 0, color, scaleX, scaleY);
    drawY += menuFont[0] & 0x7F;
    for (row = 0, buttonCode = gActionButtonMap; row < 15; row++, buttonCode++) {
        if (*buttonCode != 0) {
            draw_text(menuFont, gActionLabels[row][gEffectState[0x8E]], drawX, drawY, 2, color, scaleX, scaleY);
            draw_text(menuFont, get_action_button_text(*buttonCode), drawX, drawY, 0, color, scaleX, scaleY);
            drawY += menuFont[0] & 0x7F;
        }
    }
    draw_text(menuFont, gControlsFooterLeftText[gEffectState[0x8E]], drawX, drawY, 2, color, scaleX, scaleY);
    draw_text(menuFont, gControlsFooterRightText[gEffectState[0x8E]], drawX, drawY, 0, color, scaleX, scaleY);
}
