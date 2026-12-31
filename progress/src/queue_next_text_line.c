typedef struct TextLineNode TextLineNode;
typedef u32 (*TextLineLengthFn)(TextLineNode *, u8 *, s32);

/* One queued line of the on-screen text box (4 slots in a ring): the text
 * and the node it came from, the character offset drawn from, and the
 * wrapped length of the next line. Layout as in advance_and_draw_text_lines. */
typedef struct {
    u8 *text;
    TextLineNode *node;
    u32 charOffset;
    u32 nextLineOffset;
} TextLineQueueEntry;

u32 find_wrapped_text_line_length(TextLineQueueEntry *, u8 *, s32);
extern TextLineQueueEntry gTextLineQueue[];
extern s32 gTextLineQueueDrawIndex;
extern s32 gTextLineQueueCurrentIndex;

/* Queues the next wrapped line: advances the current-line ring index,
 * remembers the previously drawn index, bumps the draw index, then fills
 * the new slot (text, node, char offset 0) and its wrapped length. */
/**
 * Advances the 4-slot text-line ring buffers and queues one wrapped line: fills the new current slot
 * with the given text and node, char offset 0, and the wrapped length computed by
 * find_wrapped_text_line_length.
 */
void queue_next_text_line(TextLineNode *node, u8 *text) {
    s32 previousDrawIndex;
    gTextLineQueueCurrentIndex = (gTextLineQueueCurrentIndex + 1) % 4;
    previousDrawIndex = gTextLineQueueDrawIndex;
    gTextLineQueueDrawIndex = (previousDrawIndex + 1) % 4;
    gTextLineQueue[gTextLineQueueCurrentIndex].text = text;
    gTextLineQueue[gTextLineQueueCurrentIndex].node = node;
    gTextLineQueue[gTextLineQueueCurrentIndex].charOffset = 0;
    gTextLineQueue[gTextLineQueueCurrentIndex].nextLineOffset = find_wrapped_text_line_length(&gTextLineQueue[gTextLineQueueCurrentIndex], text, previousDrawIndex);
}
