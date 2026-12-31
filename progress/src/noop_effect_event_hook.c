/**
 * Empty stub in the effects code, immediately after
 * handle_effect_event (an effect dispatch-table handler) and before
 * level8_current_actor_fx_suppressed. It does nothing and returns; no
 * direct callers or ROM pointers to it were found, so any dispatch
 * table slot role is inferred from its neighbours only.
 */
void noop_effect_event_hook(void) {}
