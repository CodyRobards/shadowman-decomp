/**
 * Does nothing and returns immediately. It is one of a cluster of tiny stubs just before
 * select_next_effect_on_change and has no direct callers, so it fills a no-op callback slot reached
 * through a function pointer or table.
 */
void effect_select_noop_callback(void) {}

