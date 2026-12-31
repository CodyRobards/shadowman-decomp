/**
 * Does nothing and returns immediately (jr $ra; nop). It is the second empty stub in the cluster
 * before select_next_effect_on_change, after effect_select_noop_callback and
 * effect_select_always_true_callback, and has no direct callers, so it fills a no-op callback slot
 * reached through a function pointer or table.
 */
void effect_select_noop_callback_2(void) {}

