typedef struct {
    f32 x, y;
    s32 pad[2];
    s32 *textureIds;
    char pad2[0x57];
    u8 alpha;
} S75AA8;
extern S75AA8 gLevelGaugeState;
extern void queue_scaled_centered_sprite(f32, f32, s16, s16, s32, s32, u8);

/**
 * Queues the 64x64 base sprite of the first level gauge at the gauge's
 * position in gLevelGaugeState: the texture is taken from the state's
 * textureIds pointer plus 0x200, the palette/context argument is that
 * pointer's first word (textureIds[0]), and the alpha is the state's
 * alpha byte at +0x6B. This is the non-NULL-context counterpart of
 * queue_first_level_gauge_base_sprite; called first by
 * draw_first_level_gauge before the gauge segments/spans.
 */
void queue_first_level_gauge_base_sprite_with_context(void) {
/* Inferred frame reservation; original purpose unknown. */
char __repair_stack_padding[8];
    queue_scaled_centered_sprite(gLevelGaugeState.x, gLevelGaugeState.y, 0x40, 0x40, *gLevelGaugeState.textureIds + 0x200, *gLevelGaugeState.textureIds, gLevelGaugeState.alpha);
}
