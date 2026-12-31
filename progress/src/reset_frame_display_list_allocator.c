extern int gFrameBufferIndex;
extern int gDisplayListRemainingUnits;
extern int gFrameBufferPtrs[];
extern int gDisplayListCursor;
/**
 * Resets the frame display-list bump allocator used by alloc_display_list/alloc_vertices: restores the
 * full 0x43FF-unit budget and points the cursor at the current framebuffer's display-list base, called
 * by game_main_loop right after begin_frame_display_lists.
 */
void reset_frame_display_list_allocator(void) {
    gDisplayListRemainingUnits = 0x43FF;
    gDisplayListCursor = gFrameBufferPtrs[gFrameBufferIndex];
}

