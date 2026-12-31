/* machine draft (m2c) for gcc-2.7.2-kmc -G0 -mips3 -mgp32 -mfp32 -O2, tried by autopilot */
#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))
#define M2C_ERROR(desc) (0)
#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif

/* One queued line of the on-screen text box (4 slots in a ring, as in
 * queue_next_text_line): text and its source node, the character offset
 * drawn from, and the wrapped length of the next line. */
typedef struct {
    u8 *text;
    void *node;
    u32 charOffset;
    u32 nextLineOffset;
} TextLineQueueEntry;

extern TextLineQueueEntry gTextLineQueue[];
extern s32 gTextLineQueueDrawIndex;
extern s32 gTextLineQueueCurrentIndex;

/**
 * Clears the text pointer and character offset of all four text-line queue slots, then resets the ring indices: draw index to 0 and current index to 3, so the next queued line lands in slot 0.
 */
void reset_text_line_queue(void) {
    TextLineQueueEntry *entry;
    s32 entryIndex;

    entryIndex = 0;
    entry = gTextLineQueue;
    do {
        entry->text = NULL;
        entry->charOffset = 0;/*__repair_loop_weight*/do {
        entryIndex += 1;} while (0);
        entry += 1;
    } while (entryIndex < 4);
    gTextLineQueueDrawIndex = 0;
    gTextLineQueueCurrentIndex = 3;
}
