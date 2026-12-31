/**
 * Empty no-op effect callback (jr ra; nop). It has no direct callers, so it is reached through a
 * pointer or table as an unused callback slot, sitting among the other effect callbacks between
 * decrement_effect_life_until_expired and advance_effect_phase_and_play_sound.
 */
void noop_effect_callback_stub(void) {}

