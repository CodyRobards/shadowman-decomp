extern struct { u8 pad[0x8C]; u8 gameMode; u8 flagGated; s32 setupVariant; } gEffectState;
extern s32 gPendingNextMenuPage;
void queue_next_menu_if_not_transitioning(void);
void request_menu_stack_pop_or_finish(void);

/**
 * Sets up game mode 0 for the next mode initialisation (called through a
 * pointer/table; there are no direct callers). gameMode (+0x8C) is cleared
 * and flagGated (+0x8D) is set, so effect selection and level entries are
 * gated by progress flags. setupVariant is left unchanged. Fields are
 * written through gEffectState rather than a standalone symbol: folding
 * them changed register allocation in sibling setters.
 */
void set_game_mode_0_and_set_flag_gated(void) {
    gEffectState.gameMode = 0;
    gEffectState.flagGated = 1;
}

void set_game_mode_4_and_setup_variant_2(void) {
    gEffectState.gameMode = 4;
    gEffectState.flagGated = 0;
    gEffectState.setupVariant = 2;
}

u16 checksum_sum_bytes(u8 *p, s32 n) {
    u16 sum = 0;
    s32 i;
    for (i = 0; i < n; i++) {
        sum += *p++;
    }
    return sum;
}

void queue_pending_next_menu_or_pop_back(void) {
    if (gPendingNextMenuPage != 0) {
        queue_next_menu_if_not_transitioning();
    } else {
        request_menu_stack_pop_or_finish();
    }
}
