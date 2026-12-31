/**
 * Empty stub that does nothing and returns immediately (jr $ra; nop). It sits in the
 * table/pointer-dispatched predicate/action cluster between has_new_effect_change_trigger and
 * play_sound_1f_once, alongside script_stub_returning_zero; no direct callers are known and its exact
 * table slot is unidentified, so any arguments a dispatcher passes are ignored.
 */
void noop_script_stub(void) {}

