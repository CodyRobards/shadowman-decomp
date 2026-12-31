// draw_menu_grid_and_detail None 2515 None None
typedef struct {
    u8 r, g, b, a;
} Color;

typedef struct {
    s16 id;
    u8 icon;
    u8 flags;
    s16 detailType;
    s16 count;
    const char *names[6];
} MenuEntry;

typedef struct {
    u16 values[15];
} VideoConfig;

typedef struct {
    u8 padding[0x8E];
    u8 language;
} MenuState;

extern s32 sprintf(char *, const char *, ...);
extern void copy_cstring(char *, const char *);
extern void queue_sprite_quad(f32, f32, f32, f32, f32, f32,
                         s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void draw_text(const void *, char *, s32, s32, s32, Color, f32, f32);
extern const char *get_action_button_text(u16);
extern const u8 menuFont[];
extern const char D_20B078[], D_20B210[], D_20B280[];
extern s32 menuAssetBase;
extern f32 screenScaleX, screenScaleY;
extern MenuEntry gMenuEntries[];
extern const char *D_80030BD4[], *D_80030BEC[], *D_80030C04[], *D_80030C1C[];
extern u32 gFrameTicks;
extern s32 gPadButtons;
extern VideoConfig gActionButtonMap;
extern s32 *D_80074C20;
extern u8 gMenuLevelModeMask, D_80074C33, gMenuCursorCol, gMenuCursorRow, gMenuCursorIndex;
extern u32 D_80074C40;
extern MenuState gEffectState;
extern u8 menuLanguage;

/**
 * Draws the menu entry grid for one frame: a full-screen background quad, the highlighted cursor icon
 * (white when the selected entry is available in the current level mode, red otherwise), the selected
 * entry's detail/help text (alternating on a 360-tick timer while no pad button is held), and up to 30
 * entry icons in a 5x6 grid (dimmed when unavailable in this mode).
 */
void draw_menu_grid_and_detail(void) {
    Color color;
    char text[256];
    s32 x;
    s32 y;
    s32 textY;
    s32 row;
    s32 col;
    s32 i;

    queue_sprite_quad(0.0f, 0.0f, 0.0f, 0.0f, screenScaleX, screenScaleY, 320, 240, menuAssetBase + 0x200, menuAssetBase, 0, 1, 255, 255, 255, 255);
    if (++D_80074C33 >= 12) {
        D_80074C33 = 0;
    }
    i = (D_80074C33 >> 2) + 26;
    x = gMenuCursorCol * 31 + 86;
    y = gMenuCursorRow * 27 + 26;
    if ((gMenuEntries[gMenuCursorIndex].flags & 8) && (gMenuEntries[gMenuCursorIndex].flags & gMenuLevelModeMask)) {
        color.r = color.g = color.b = 255;
    } else {
        color.r = 255;
        color.g = color.b = 0;
    }
    queue_sprite_quad(x, y, 0.0f, 0.0f, screenScaleX, screenScaleY, 32, 24, D_80074C20[i] + 32, D_80074C20[i], 0, 0, color.r, color.g, color.b, 255);

    if ((gMenuEntries[gMenuCursorIndex].flags & 8) && (gMenuEntries[gMenuCursorIndex].flags & gMenuLevelModeMask)) {
        textY = 0;
        color.r = color.g = color.b = color.a = 255;
        if (gPadButtons == 0 && gMenuEntries[gMenuCursorIndex].detailType != 2) {
            D_80074C40 += gFrameTicks;
            if (D_80074C40 >= 360.0f) {
                D_80074C40 -= 360.0f;
            }
        } else {
            D_80074C40 = 0;
        }
        switch (D_80074C40 / 180) {
        case 0:
            if (gMenuEntries[gMenuCursorIndex].count != -1) {
                sprintf(text, D_20B078, gMenuEntries[gMenuCursorIndex].names[menuLanguage], gMenuEntries[gMenuCursorIndex].count);
} else if (gMenuEntries[gMenuCursorIndex].id == 7) { if (gMenuLevelModeMask == 2) { copy_cstring(text, D_80030BD4[menuLanguage]); } else { copy_cstring(text, gMenuEntries[gMenuCursorIndex].names[menuLanguage]); } } else { copy_cstring(text, gMenuEntries[gMenuCursorIndex].names[menuLanguage]); }
            textY = 205;
            break;
        case 1:
            switch (gMenuEntries[gMenuCursorIndex].detailType) {
            case 0:
                sprintf(text, D_20B210, get_action_button_text(gActionButtonMap.values[8]), get_action_button_text(gActionButtonMap.values[9]), D_80030BEC[gEffectState.language], get_action_button_text(gActionButtonMap.values[6]), D_80030C04[gEffectState.language]);
                textY = 200;
                break;
            case 1:
                sprintf(text, D_20B280, get_action_button_text(gActionButtonMap.values[8]), get_action_button_text(gActionButtonMap.values[9]), get_action_button_text(gActionButtonMap.values[6]), D_80030C1C[menuLanguage]);
                textY = 205;
                break;
            }
            break;
        }
        draw_text(menuFont, text, 0, textY, 1, color, 1.0f, 1.0f);
    }

    i = 0;
    for (row = 0; row < 6; row++) {
        for (col = 0; col < 5; col++, i++) {
            if (i >= 30) {
                return;
            }
            if (gMenuEntries[i].id != -1 && (gMenuEntries[i].flags & 0x38)) {
                if (gMenuEntries[i].flags & 0x10) {
                    x = 40;
                    y = 95;
                    color.r = color.g = color.b = color.a = 255;
                } else if (gMenuEntries[i].flags & 0x20) {
                    x = 257;
                    y = 95;
                    color.r = color.g = color.b = color.a = 255;
                } else {
                    x = col * 31 + 86;
                    y = row * 27 + 26;
                    if (gMenuEntries[i].flags & gMenuLevelModeMask) {
                        color.r = color.g = color.b = color.a = 255;
                    } else {
                        color.r = color.g = color.b = 150;
                        color.a = 128;
                    }
                }
                queue_sprite_quad(x, y, 0.0f, 0.0f, screenScaleX, screenScaleY, 32, 24, D_80074C20[gMenuEntries[i].icon] + 32, D_80074C20[gMenuEntries[i].icon], 0, 0, color.r, color.g, color.b, color.a);
            }
        }
    }
}
