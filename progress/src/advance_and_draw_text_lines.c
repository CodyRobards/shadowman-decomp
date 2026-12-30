typedef struct {
    u8 pad0[8];
    s32 styleCode;
    u8 padC[5];
    u8 red;
    u8 green;
    u8 blue;
} TextLineStyleInfo;

typedef struct {
    u8 pad0[0xC];
    TextLineStyleInfo *styleInfo;
} TextLineNode;

typedef struct {
    u8 *text;
    TextLineNode *node;
    u32 charOffset;
    u32 nextLineOffset;
} TextLineQueueEntry;

typedef struct {
    u8 pad0[0x384];
    s32 messageDone;
} TextQueueScriptState;

void draw_font_text(u8 *, u32, u8 *, s16, s32, s32, s32, s32);
u32 text_line_length(u8 *);
void queue_next_text_line(TextLineNode *, u8 *);
extern TextLineQueueEntry gTextLineQueue[];
extern s32 gTextLineQueueDrawIndex;
extern s32 gTextLineQueueCurrentIndex;
extern s32 gTextLineStyleCode;
extern s32 gFrameTicks;
extern TextQueueScriptState gScriptQueueState;
extern u8 gEffectState[];
extern u8 menuFont[];

/**
 * Advance the on-screen text queue and draw its lines. While the current
 * queued line has more text, queue the text after its line-break offset as
 * the next line (up to twice the frame tick count); when it runs out, mark
 * the script message done. Then draw each of the four queued lines in
 * turn, stacked by row, unless effect state 2 suppresses the drawing.
 */
void advance_and_draw_text_lines(void) {
    s32 i;
    TextLineQueueEntry *entry;
    TextLineStyleInfo *styleInfo;

    if (gTextLineQueue[gTextLineQueueCurrentIndex].text != NULL) {
        for (i = 0; i < gFrameTicks * 2; i++) {
#define CUR gTextLineQueue[gTextLineQueueCurrentIndex]
            CUR.charOffset = CUR.nextLineOffset;
            if (CUR.charOffset >= CUR.nextLineOffset) {
                if (CUR.charOffset < text_line_length(CUR.text)) {
                    CUR.charOffset = CUR.nextLineOffset;
                    queue_next_text_line(CUR.node, CUR.text + CUR.nextLineOffset);
                } else {
                    gScriptQueueState.messageDone = -1;
                }
            }
        }
    }
    for (i = 0; i < 4; i++) {
        TextLineQueueEntry *entry = &gTextLineQueue[(gTextLineQueueDrawIndex + i) % 4];
        if (entry->text != NULL) {
            styleInfo = entry->node->styleInfo;
            gTextLineStyleCode = styleInfo->styleCode;
            if (gEffectState[2] == 0) {
                draw_font_text(menuFont, entry->charOffset, entry->text,
                              (s16)((((menuFont[0] & 0x7F) - 2) * i) + *(f32 *)(uintptr_t)0x21B194),
                              styleInfo->red, styleInfo->green, styleInfo->blue, 0xFF);
            }
        }
    }
}
