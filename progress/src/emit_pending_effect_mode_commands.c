typedef struct { u32 w0; u32 w1; } Gfx;
extern s32 gSystemFlags;
extern u8 D_8002C1BD;
extern Gfx *gDisplayListPos;
extern s32 gActiveFadeMode;
extern u8 gFreezeUpdates;

#define PUSH(a, b) { Gfx *g = gDisplayListPos++; g->w0 = (a); g->w1 = (b); }

/**
 * Emits a fixed alternate render-mode display-list block used at the start
 * of effect/model/sprite drawing (draw_mirrored_effect_models,
 * update_and_draw_particles, render_frame_sprites_and_effect_overlay):
 * while the pending-mode byte D_8002C1BD is set, no fade is active
 * (gActiveFadeMode bit 0 clear), system flag 0x40 is set and updates are
 * not frozen, it clears D_8002C1BD and pushes six Gfx words to
 * gDisplayListPos -- an E7 marker, other-mode L/H sets (E3/E2), a geometry
 * mode pair (FC with disable mask FF33FFFF), a D9 word, and the closing E7
 * marker. Callers emit their normal mode words right after this block.
 * Does nothing (and leaves the byte set) while any condition is false.
 */
void emit_pending_effect_mode_commands(void) {
    if (D_8002C1BD != 0 && !(gActiveFadeMode & 1) && (gSystemFlags & 0x40) && gFreezeUpdates == 0) {
        D_8002C1BD = 0;
        PUSH(0xE7000000, 0);
        PUSH(0xE3000A01, 0);
        PUSH(0xE200001C, 0x504A50);
        PUSH(0xFC121824, 0xFF33FFFF);
        PUSH(0xD9FEFFFF, 0);
        PUSH(0xE7000000, 0);
    }
}
