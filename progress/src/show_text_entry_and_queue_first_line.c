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

s32 queue_next_text_line();
s32 reset_text_line_queue();
extern s32 gCurrentTextEntryIndex;
extern char gTextEntries[];

/**
 * Text script handler (no direct callers; reached through a pointer/table): stores the text-entry
 * index from the script word at scriptCursor+4 into gCurrentTextEntryIndex, resets the text-line
 * queue, queues the first wrapped line of that entry (gTextEntries + index*0x18, text at +0x10), and
 * returns scriptCursor+8.
 */
void *show_text_entry_and_queue_first_line(void *scriptCursor) {
    void *textEntry;

    gCurrentTextEntryIndex = M2C_FIELD(scriptCursor, s32 *, 4);
    reset_text_line_queue();
    textEntry = (M2C_FIELD(scriptCursor, s32 *, 4) * 0x18) + gTextEntries;
    queue_next_text_line(textEntry, M2C_FIELD(textEntry, s32 *, 0x10));
    return scriptCursor + 8;
}

