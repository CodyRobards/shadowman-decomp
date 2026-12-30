/* Scrolling-text state (init by start_scrolling_text from a loaded text asset):
 * textBase is the start of the allocated text, text the cursor of the
 * next unconsumed line, scrollY the base Y (starts at the screen height
 * and decreases over time), lineOffset the total height of lines already
 * scrolled off the top, fadeStarted marks that the end-of-text fade is
 * running. */
typedef struct {
    u8 *textBase;
    u8 *text;
    f32 scrollY;
    f32 lineOffset;
    u8 fadeStarted;
} ScrollingTextState;
typedef struct { u8 lineHeight; } Font;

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
extern ScrollingTextState gScrollingTextState;
extern f32 gFrameDelta;
extern s32 gScriptQueueState;

/**
 * Draws the current block of scrolling text one line at a time.
 * scrollY creeps up by the frame delta; lines are drawn centred in
 * white (font 0, or font 3 after a "/f" marker at the line start)
 * from scrollY+lineOffset down to the bottom of the screen. Lines
 * that have scrolled off the top (y <= 0) are consumed: the text
 * cursor and lineOffset advance past them so later frames start
 * after them. When the text runs out, a screen fade is started
 * once; after the fade, the default camera pointers are restored,
 * any queued script state's texture slots are freed, and the
 * current view is switched to the ROM view record at D_2286E8.
 */
void draw_scrolling_text(void)
{
    u8 lineBuffer[0x100];
    u8 *cursor;
    f32 lineY;
    s32 fontIndex;

    cursor = gScrollingTextState.text;
    gScrollingTextState.scrollY -= gFrameDelta * *(f32 *)0x201440;
    lineY = gScrollingTextState.scrollY + gScrollingTextState.lineOffset;
    if (*cursor == 0) {
        if (gScrollingTextState.fadeStarted != 0) {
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
            gScrollingTextState.fadeStarted = 1;
        }
    }
    do {
        fontIndex = 0;
        {
            u8 *lineOut;
            if (cursor[0] == '/') {
                lineOut = lineBuffer;
                if (cursor[1] == 'f') {
                    fontIndex = 3;
                    cursor += 2;
                }
                goto parse_line;
            }
            lineOut = &lineBuffer[0];
parse_line:
            cursor = copy_text_line(lineOut, cursor);
        }
        draw_centered_text((s32)gFonts[fontIndex], lineBuffer, (s16)(s32)lineY, 0xFF, 0xFF, 0xFF, 0xFF);
        lineY += (f32)(gFonts[fontIndex]->lineHeight & 0x7F);
        if (lineY <= 0.0f) {
            do { gScrollingTextState.text = cursor; } while (0);
            gScrollingTextState.lineOffset += (f32)(gFonts[fontIndex]->lineHeight & 0x7F);
        }
    } while (lineY < (f32)gScreenHeight);
}
