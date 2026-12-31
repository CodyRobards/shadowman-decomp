struct S { float centerX, centerY; int pad[2]; int *texturePalette; char pad2[0x57]; unsigned char alpha; };
extern struct S gLevelGaugeState;
void queue_scaled_centered_sprite(float, float, int, int, int, int, int);
/**
 * Queues the 64x64 base sprite of the first level gauge at the gauge's
 * position in gLevelGaugeState: the texture is taken from the state's
 * texture/palette pointer plus 0x200, the palette is that pointer's
 * first word, and the alpha byte is the state's trailing byte. Called
 * first by draw_first_level_gauge_alt before the gauge value spans.
 */
void queue_first_level_gauge_base_sprite(void) {
/* Inferred frame reservation; original purpose unknown. */
char __repair_stack_padding[8];
    queue_scaled_centered_sprite(gLevelGaugeState.centerX, gLevelGaugeState.centerY, 0x40, 0x40, *gLevelGaugeState.texturePalette + 0x200, *gLevelGaugeState.texturePalette, gLevelGaugeState.alpha);
}
