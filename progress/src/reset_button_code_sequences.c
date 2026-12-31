extern struct ButtonCodeSequenceState gButtonCodeSequences[];
extern char gButtonCodeToggleFlags[];

/**
 * Clears both hidden button-code sequences: each slot's toggle flag in
 * gButtonCodeToggleFlags and its entry's sequenceProgress in gButtonCodeSequences
 * are reset to 0. Called from init_game_systems at startup; the sequences are then
 * advanced by update_button_code_sequences.
 */
void reset_button_code_sequences(void) {
    s32 slot;
    for (slot = 0; slot < 2; slot++) {
        gButtonCodeToggleFlags[slot] = 0;
        gButtonCodeSequences[slot].sequenceProgress = 0;
    }
}
