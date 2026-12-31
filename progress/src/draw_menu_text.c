typedef struct {
    u8 r, g, b, a;
} TextColor;

typedef struct TextValue {
    u8 pad[8];
    u16 flags;
    s16 digits;
    f32 mask;
    f32 high;
    f32 low;
    char **choices;
} TextValue;

typedef struct TextLine {
    char *format[6];
    u16 x, y;
    u16 align, flags;
    s16 font;
    TextColor color;
    u8 pad[2];
    TextValue *value;
    u8 pad2[8];
    struct TextLine *next;
} TextLine;

extern u8 *gFonts[];
extern u8 gEffectState[];
extern u8 gButtonCodeToggleFlags;
extern u16 gScreenWidth;
extern char gTextStrFormat[];
extern char gTextIntFormat[];

char *format_float(f32, s16);
s32 sprintf(char *, const char *, ...);
s32 measure_text_width(u8 *, u8 *);
void draw_text(u8 *, u8 *, s16, s16, s32, TextColor, f32, f32);
f32 get_text_value(TextValue *);
f32 get_menu_alpha(void *, s16);
void get_menu_scale(void *, s16, f32 *, f32 *);

/**
 * Draws a menu's linked list of TextLine entries each frame: resolves every line's TextValue into text
 * (choice string, decimal or integer), applies the fade timer's alpha and scale, dims lines that are
 * not the selected one, and draws them aligned with the right font. Lines flagged 0x100 are skipped
 * unless gButtonCodeToggleFlags is set. Used by the menu update while the menu's text flag is on.
 */
void draw_menu_text(void *menu, u16 x, u16 y, TextLine *line, TextLine *selected, s32 timer) {
    char buffer[256];
    TextColor color;
    f32 scaleX;
    f32 scaleY;
    u16 fade = timer;
    f32 alphaScale;

    get_menu_scale(menu, (s16)timer, &scaleX, &scaleY);
    alphaScale = get_menu_alpha(menu, (s16)timer);
    if (line != NULL) {
        f32 limit = *(f32 *)0x201E38;
        do {
            u8 *font = gFonts[line->font];
            u16 flags = line->flags;
            u16 drawX;
            u16 drawY;
            u8 *text;
            TextValue *value;
            if (flags & 1) {
                drawX = line->x;
                drawY = line->y;
            } else {
                drawX = x;
                if (flags & 0x10) {
                    drawX = line->x;
                    y = line->y;
                    x = drawX;
                }
                drawY = y;
            }
            color = line->color;
            if (line != selected) {
                color.a = 0x5A;
                if (line->flags & 0x80) {
                    color.r >>= 1;
                    color.g >>= 1;
                    color.b >>= 1;
                }
            }
            if (((u32)fade << 16) != 0) {
                f32 alpha = (f32)color.a * alphaScale;
                u32 converted;
                if (!(limit <= alpha)) {
                    converted = (s32)alpha;
                } else {
                    converted = (s32)(alpha - limit) | 0x80000000;
                }
                color.a = converted;
            }
            value = line->value;
            if (value != NULL) {
                f32 number = get_text_value(value);
                if (value->flags & 4) {
                    f32 low = value->low;
                    number -= low;
                    number *= *(f32 *)0x201E3C / (value->high - low);
                } else if (value->flags & 8) {
                    s32 bits = (s32)number;
                    number = 0.0f;
                    if (bits & (s32)value->mask) {
                        number = *(f32 *)0x201E40;
                    }
                }
                if (value->choices != NULL) {
                    if (value->flags & 0x20) {
                        const char *format = gTextStrFormat;
                        u8 lang = gEffectState[0x8E];
                        sprintf(buffer, format, line->format[lang],
                                      value->choices[(s32)number * 6 + lang]);
                    } else {
                        char *choice = value->choices[(s32)number];
                        sprintf(buffer, gTextStrFormat, line->format[gEffectState[0x8E]], choice);
                    }
                } else if (value->digits != 0) {
                    char *formatted = format_float(number, value->digits);
                    sprintf(buffer, gTextStrFormat, line->format[gEffectState[0x8E]], formatted);
                } else {
                    sprintf(buffer, gTextIntFormat, line->format[gEffectState[0x8E]], (s32)number);
                }
                text = (u8 *)buffer;
            } else {
                text = (u8 *)line->format[gEffectState[0x8E]];
            }
            if (!(line->flags & 0x100) || gButtonCodeToggleFlags != 0) {
                u16 align = line->align;
                if (align & 4) {
                    if (align & 1) {
                        s32 width = measure_text_width(font, (u8 *)line->format[gEffectState[0x8E]]);
                        drawX = (u32)(gScreenWidth - (s16)width) >> 1;
                    } else if (align & 2) {
                        drawX -= measure_text_width(font, (u8 *)line->format[gEffectState[0x8E]]);
                    }
                    draw_text(font, text, (s16)drawX, (s16)drawY, line->align & 0xFFFC,
                                  color, scaleX, scaleY);
                } else {
                    draw_text(font, text, (s16)drawX, (s16)drawY, line->align,
                                  color, scaleX, scaleY);
                }
            }
            line = line->next;
            y += *font & 0x7F;
        } while (line != NULL);
    }
}

