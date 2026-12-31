typedef struct {
    s32 textBase;
    s32 text;
    f32 scrollY;
    s32 lineOffset;
    s8 fadeStarted;
} ScrollingTextStateInit;

extern s32 gScrollingTextState;
extern u16 gScreenHeight;
extern s32 D_8002D18C;
extern s32 gEntryUnpackReplyQueue;
extern s8 D_8007DB7E;

s32 alloc_zeroed_block(s32, s32, s32);
s32 unpack_archive_entry_sync(s16, s32, s32, s32 *);
s32 asset_length(s32, s16);
s32 load_and_rebase_archive_entry(s32, u16);
void reset_text_line_queue(void);

/**
 * Starts a new block of scrolling text. Resets the text line queue,
 * allocates a zeroed buffer sized to the text asset (archive arg0, entry
 * arg1) plus one byte, and requests its load/decompression into that
 * buffer with gEntryUnpackReplyQueue as the reply queue. It then
 * initialises gScrollingTextState (layout as in draw_scrolling_text):
 * textBase and the text cursor both point at the buffer, lineOffset and
 * fadeStarted are cleared, and scrollY starts at the screen height so the
 * text creeps in from the bottom. Finally it sets D_8007DB7E and loads
 * archive entry 0x35 through load_and_rebase_archive_entry into D_8002D18C. Called from
 * execute_script_command.
 */
void start_scrolling_text(s32 archive, s16 textEntry)
{
    s32 textBuffer;
    ScrollingTextStateInit *state;
    s32 screenHeight;

    reset_text_line_queue();
    textBuffer = alloc_zeroed_block(asset_length(archive, textEntry) + 1, 2, 0);
    state = (ScrollingTextStateInit *)&gScrollingTextState;
    state->text = textBuffer;
    unpack_archive_entry_sync(textEntry, textBuffer, archive, &gEntryUnpackReplyQueue);
    state->textBase = textBuffer;
    state->fadeStarted = 0;
    state->text = textBuffer;
    state->lineOffset = 0;
    screenHeight = gScreenHeight;
    D_8007DB7E = 1;
    state->scrollY = (f32)screenHeight;
    D_8002D18C = load_and_rebase_archive_entry(0x35, screenHeight);
}
