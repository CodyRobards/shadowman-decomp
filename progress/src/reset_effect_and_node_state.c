extern s32 gEffectState;
void reset_node_graph_state(void);

/**
 * Resets effect-system state when the game mode is initialised or a level transition completes: clears
 * the flag bytes and words in gEffectState, sets its +0x30 word to -1 and its +0x18 float to the ROM
 * constant, then resets the node graph.
 */
void reset_effect_and_node_state(void) {
    s8 *effectStateBytes = (s8 *)&gEffectState;
    f32 resetFloat = *(f32 *)0x202138;
    effectStateBytes[2] = 0;
    effectStateBytes[3] = 0;
    effectStateBytes[5] = 0;
    effectStateBytes[6] = 0;
    effectStateBytes[0x20] = 0;
    effectStateBytes[0x21] = 0;
    effectStateBytes[0x23] = 0;
    effectStateBytes[0xB] = 0;
    *(s32 *)(effectStateBytes + 0x24) = 0;
    *(s32 *)(effectStateBytes + 0x28) = 0;
    *(s32 *)(effectStateBytes + 0x30) = -1;
    *(s32 *)(effectStateBytes + 0x38) = 0;
    *(s32 *)(effectStateBytes + 0x3C) = 0;
    *(f32 *)(effectStateBytes + 0x18) = resetFloat;
    reset_node_graph_state();
}
