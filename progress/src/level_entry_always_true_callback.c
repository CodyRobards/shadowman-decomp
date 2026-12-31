/**
 * Always returns 1 and ignores its arguments. It sits between restore_camera_and_start_level_entry and
 * set_entry_totals_from_table_entry in the level-entry helpers and has no direct callers, so it fills
 * an always-true callback slot reached through a function pointer or table (mirroring
 * effect_select_always_true_callback).
 */
unsigned int level_entry_always_true_callback(unsigned int a, unsigned int b, unsigned int c, unsigned int d) { return 0 + (1); }

