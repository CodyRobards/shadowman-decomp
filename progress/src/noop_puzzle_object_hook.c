/**
 * Empty no-op hook in the puzzle-object code (between advance_triggered_object_state /
 * update_puzzle_part_height neighbours). It has no direct callers in this build and is reached through
 * a pointer/table; the empty body marks an unused slot.
 */
void noop_puzzle_object_hook(void) {}

