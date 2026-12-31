/**
 * Empty no-op hook (jr ra; nop). Its only caller is update_frame_phase2, which calls it between
 * update_palette_cycling() and draw_view_model() during the second phase of the per-frame update;
 * nothing is passed and the result is dropped.
 */
void noop_frame_phase2_hook(void) {}

