typedef struct { u8 r, g, b, a; } TextColor;
typedef struct TextLine {
    s32 image[6];
    s16 x;
    s16 y;
    u8 unk1C;
    s8 font;
    u16 width;
    TextColor color;
    struct TextLine *next;
} TextLine;
typedef struct { u8 pad[0x8E]; u8 language; } TextSettings;
extern u8 *gFonts[];
extern TextSettings gEffectState;
void draw_text_wrapped(u8 *, s32, s16, s16, u8, TextColor, f32, f32, s16);
void draw_text(u8 *, s32, s16, s16, u8, TextColor, f32, f32);
f32 get_menu_alpha(void *, s16);
void get_menu_scale(void *, s16, f32 *, f32 *);

/**
 * Draws a linked list of static menu text lines at the menu scale/fade for the given transition
 * amount: each line uses its font and the language-selected image, a (0,0) position continues from the
 * previous line's end, and y advances by the font's line height.
 */
void draw_menu_text_list(void *menuState, TextLine *line, s16 fadeAmount) {
    TextColor color;
    u32 hiBit;
    f32 px, py;
    f32 alphaFade;
    f32 limit;
    f32 alpha;
    s16 x, y;
    u8 *font;
    u8 **fontTable;

    if (line != NULL) {
        get_menu_scale(menuState, fadeAmount, &px, &py);
        alphaFade = get_menu_alpha(menuState, fadeAmount);
        x = line->x;
        y = line->y;
        limit = *(f32 *)0x201E44;
        fontTable = gFonts;
        hiBit = 0x80000000;
        do {
            font = fontTable[line->font];
            color = line->color;
            if (fadeAmount != 0) {
                u32 t;
                alpha = color.a * alphaFade;
                t = (u32)alpha;
                color.a = t;
            }
            if (*(s32 *)&line->x != 0) {
                x = line->x;
                y = line->y;
            }
            if (line->width != 0) {
                draw_text_wrapped(font, line->image[gEffectState.language], x, y, line->unk1C, color, px, py, line->width);
            } else {
                draw_text(font, line->image[gEffectState.language], x, y, line->unk1C, color, px, py);
            }
            y += *font & 0x7F;
            line = line->next;
        } while (line != NULL);
    }
}
