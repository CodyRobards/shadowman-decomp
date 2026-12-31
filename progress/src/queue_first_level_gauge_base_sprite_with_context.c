typedef struct {
    f32 x, y;
    s32 pad[2];
    s32 *p10;
    s32 pad2[0x14];
    f32 f68;
} S75AA8;
extern S75AA8 gLevelGaugeState;
extern void queue_scaled_centered_sprite(f32, f32, s16, s16, s32, s32, u8);

void queue_first_level_gauge_base_sprite_with_context(void) {
/* Inferred frame reservation; original purpose unknown. */
char __repair_stack_padding[8];
    queue_scaled_centered_sprite(gLevelGaugeState.x, gLevelGaugeState.y, 0x40, 0x40, *gLevelGaugeState.p10 + 0x200, *gLevelGaugeState.p10, ((u8 *)&gLevelGaugeState)[0x6B]);
}

