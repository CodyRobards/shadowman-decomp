s32 is_light_sphere_visible(void *);
void apply_light_to_vertices(void *);
extern u16 D_80052776;
extern f32 D_00202400;

/**
 * Animates one timed pool light (kind 5, case 3 in emit_entity_pool_lights) for a frame. The light's
 * countdown at +0x42 is decremented by D_80052776 (the low half of gFrameTicks, +2 in the assembly);
 * when it reaches zero it reloads from the step period at +0x50, advances the sequence index at +0x40
 * (wrapping to 0 when the byte at +0x44 sequence terminator is hit), and sets the scale at +0x18 to
 * (sequence[index] - '0') times the constant at 0x202400. Then, if the light's sphere is visible, its
 * shades are applied to its vertices. Field layout matches SequencedPoolLight in
 * animate_sequenced_pool_li
 */
void animate_timed_pool_light(void *light) {
    s32 ticksLeft;
    s32 reloadedTicks;
    s16 sequenceIndex;

    ticksLeft = *(u16 *)((u8 *)light + 0x42) - D_80052776;
    *(u16 *)((u8 *)light + 0x42) = ticksLeft;
    if ((s16)ticksLeft <= 0) {
        reloadedTicks = ticksLeft + *(u16 *)((u8 *)light + 0x50);
        sequenceIndex = *(u16 *)((u8 *)light + 0x40) + 1;
        *(u16 *)((u8 *)light + 0x42) = reloadedTicks;
        *(u16 *)((u8 *)light + 0x40) = sequenceIndex;
        if (*(u8 *)(*(u8 **)((u8 *)light + 0x44) + sequenceIndex) == 0) {
            *(u16 *)((u8 *)light + 0x40) = 0;
        }
        sequenceIndex = *(s16 *)((u8 *)light + 0x40);
        *(f32 *)((u8 *)light + 0x18) = (f32)((s32)(*(u8 *)(*(u8 **)((u8 *)light + 0x44) + sequenceIndex) - 0x30)) * *(f32 *)0x202400;
    }
    if (is_light_sphere_visible(light) != 0) {
        apply_light_to_vertices(light);
    }
}

