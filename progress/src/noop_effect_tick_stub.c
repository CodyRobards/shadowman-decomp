/**
 * Empty effect callback stub: it sits between the effect life-tick callback
 * decrement_effect_life_until_expired and advance_effect_phase_and_play_sound,
 * in a run of table-dispatched effect handlers (no direct callers), and does
 * nothing. Effect types that need no per-tick behaviour point their callback
 * slot here; the effect argument is ignored.
 */
void noop_effect_tick_stub(void *effect) {}
