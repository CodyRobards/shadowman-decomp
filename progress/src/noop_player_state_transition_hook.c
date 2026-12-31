/**
 * Empty hook called by the player actor update with -1 at attack-timer expiries and player state
 * transitions. It does nothing; the -1 argument is ignored, and the call sites keep running their
 * surrounding flag/timer updates.
 */
void noop_player_state_transition_hook(void) {}

