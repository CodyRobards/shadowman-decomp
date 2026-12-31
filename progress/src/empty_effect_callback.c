/**
 * Does nothing and returns immediately. It sits among the effect handlers (between the effect-owner
 * tick and lifetime init) and has no direct callers, so it fills a no-op effect callback slot reached
 * through a function pointer or table.
 */
void empty_effect_callback(void) {}

