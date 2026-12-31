extern struct { u8 pad[0x8C]; u8 gameMode; u8 flagGated; s32 setupVariant; } gEffectState;

/**
 * Sets up game mode 4 for the next mode initialisation (called through a
 * pointer/table; there are no direct callers). gameMode is the byte other
 * code knows as gGameMode: mode 4 is one of the special sessions that
 * select_next_effect serves from the level-entry table, and
 * reset_effect_state_by_game_mode loads its entry totals from that table.
 * flagGated is cleared, so effect-code selection cycles freely and level
 * entries are not gated by progress flags (both read this byte; setting it
 * makes them trigger/flag-driven instead). setupVariant (+0x90) is set to
 * 2, the case init_game_mode branches on to pick its script entry point,
 * music and screen fade. Neighbouring setters follow the same pattern for
 * modes 0 and 1. The fields are written through gEffectState rather than
 * the standalone gGameMode symbol: folding them changed register allocation
 * in sibling functions.
 */
void set_game_mode_4_and_setup_variant_2(void) {
    gEffectState.gameMode = 4;
    gEffectState.flagGated = 0;
    gEffectState.setupVariant = 2;
}
