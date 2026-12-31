/**
 * Empty no-op hook in the stream-entry/level-transition code, sitting between flag_is_set and
 * process_pending_level_transition. It has no direct callers in this build and no ROM pointer to it;
 * the empty body marks an unused slot reached only through a runtime table, if at all.
 */
void noop_stream_entry_hook(void) {}

