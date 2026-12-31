/**
 * Does nothing and returns immediately. It sits among the effect handlers and has no direct callers,
 * so it serves as a no-op callback slot reached through a function pointer or table.
 */
void effect_noop_callback(void) {}

