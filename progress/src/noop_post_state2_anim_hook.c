/**
 * No-op hook after a state-2 actor animation: returns doing nothing.
 * play_actor_state_animation calls it (dropping any result) after
 * playing the state-2 animation when lookup_actor_table_value for
 * the actor index and animState is 5 or 6, so it is a placeholder
 * for post-animation work that currently does nothing.
 */
void noop_post_state2_anim_hook(void) {}
