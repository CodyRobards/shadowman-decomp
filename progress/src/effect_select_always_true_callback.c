/**
 * Always-true effect-select callback stub. It is one of the tiny stubs just
 * before select_next_effect_on_change (next to effect_select_noop_callback),
 * has no direct callers, and fills a callback slot reached through a table:
 * whatever the slot would have selected, it reports success (1) without
 * doing anything.
 */
s32 effect_select_always_true_callback(void) {
    return 1;
}
