extern struct { u8 pad[0x8C]; u8 a; u8 b; s32 c; } gEffectState;
extern s32 gPendingNextMenuPage;
void queue_next_menu_if_not_transitioning(void);
void request_menu_stack_pop_or_finish(void);

void set_game_mode_0_and_set_flag_gated(void) {
    gEffectState.a = 0;
    gEffectState.b = 1;
}

void set_game_mode_4_and_setup_variant_2(void) {
    gEffectState.a = 4;
    gEffectState.b = 0;
    gEffectState.c = 2;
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
