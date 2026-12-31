/**
 * No-op debug/trace hook called at the start of level load and reset paths: its empty variadic body
 * only spills the register arguments ($a0-$a3) to the stack argument area and returns. Each of its 14
 * callers (load_level, reset_transition_and_clear_entry_table, activate_current_level, etc.) passes a
 * distinct overlay address in $a0 as a call-site tag, which the stub ignores — consistent with a
 * tracing call compiled out for retail. The tag bytes live in an overlay segment that is not loaded
 * here, so their exact content is unverified.
 */
void debug_trace_stub(s32 tag, ...) {
}

