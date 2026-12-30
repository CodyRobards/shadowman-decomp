typedef struct {
    s32 f0;
    u8 *f4;
    f32 f8;
    f32 fC;
    u8 f10;
} Rec670;
typedef struct { u8 h; } Font;

void draw_centered_text(s32 arg0, u8 *arg1, s32 arg2, u8 arg3, u8 arg4, u8 arg5, u8 arg6);
u8 *copy_text_line(u8 *arg0, u8 *arg1);
void start_screen_fade(s32 arg0, s16 arg1, s8 arg2, s8 arg3, s8 arg4);
s32 screen_fade_active(void);
void restore_default_camera_pointers(void);
void free_texture_heap_slots_for_owner(s32);
extern s32 D_2286E8;
extern u16 gScreenHeight;
extern s8 gCurrentViewChanged;
extern Font *gFonts[];
extern s32 *gCurrentView;
extern Rec670 gScrollingTextState;
extern f32 gFrameDelta;
extern s32 gScriptQueueState;

void draw_scrolling_text(void)
{
    u8 buf[0x100];
    u8 *str;
    f32 y;
    s32 font;

    str = gScrollingTextState.f4;
    gScrollingTextState.f8 -= gFrameDelta * *(f32 *)0x201440;
    y = gScrollingTextState.f8 + gScrollingTextState.fC;
    if (*str == 0) {
        if (gScrollingTextState.f10 != 0) {
            if (!(screen_fade_active() & 0xFF)) {
                restore_default_camera_pointers();
                if (gScriptQueueState != 0) {
                    free_texture_heap_slots_for_owner(gScriptQueueState);
                    gScriptQueueState = 0;
                }
                gCurrentViewChanged = 1;
                gCurrentView = &D_2286E8;
            }
        } else {
            start_screen_fade(0, 0xF0, 0, 0, 0);
            gScrollingTextState.f10 = 1;
        }
    }
    do {
        font = 0;
        {
            u8 *out;
            if (str[0] == '/') {
                out = buf;
                if (str[1] == 'f') {
                    font = 3;
                    str += 2;
                }
                goto parse_line;
            }
            out = &buf[0];
parse_line:
            str = copy_text_line(out, str);
        }
        draw_centered_text((s32)gFonts[font], buf, (s16)(s32)y, 0xFF, 0xFF, 0xFF, 0xFF);
        y += (f32)(gFonts[font]->h & 0x7F);
        if (y <= 0.0f) {
            do { gScrollingTextState.f4 = str; } while (0);
            gScrollingTextState.fC += (f32)(gFonts[font]->h & 0x7F);
        }
    } while (y < (f32)gScreenHeight);
}
