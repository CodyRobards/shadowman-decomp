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
void func_80221A50(u8 *, s32, s16, s16, u8, TextColor, f32, f32, s16);
void func_80221CE8(u8 *, s32, s16, s16, u8, TextColor, f32, f32);
f32 get_menu_alpha(void *, s16);
void get_menu_scale(void *, s16, f32 *, f32 *);

void draw_menu_text_list(void *arg0, TextLine *line, s16 arg2) {
    TextColor color;
    u32 hiBit;
    f32 px, py;
    f32 fade;
    f32 limit;
    f32 alpha;
    s16 x, y;
    u8 *font;
    u8 **fontTable;

    if (line != NULL) {
        get_menu_scale(arg0, arg2, &px, &py);
        fade = get_menu_alpha(arg0, arg2);
        x = line->x;
        y = line->y;
        limit = *(f32 *)0x201E44;
        fontTable = gFonts;
        hiBit = 0x80000000;
        do {
            font = fontTable[line->font];
            color = line->color;
            if (arg2 != 0) {
                u32 t;
                alpha = color.a * fade;
                t = (u32)alpha;
                color.a = t;
            }
            if (*(s32 *)&line->x != 0) {
                x = line->x;
                y = line->y;
            }
            if (line->width != 0) {
                func_80221A50(font, line->image[gEffectState.language], x, y, line->unk1C, color, px, py, line->width);
            } else {
                func_80221CE8(font, line->image[gEffectState.language], x, y, line->unk1C, color, px, py);
            }
            y += *font & 0x7F;
            line = line->next;
        } while (line != NULL);
    }
}
