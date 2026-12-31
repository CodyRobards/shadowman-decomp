/**
 * Empty attack-transition hook for the player actor. update_player_actor_behaviour
 * calls it with -1 at three attack-state transitions (committing or beginning an
 * attack and finishing its animation); the argument is ignored and nothing happens,
 * so the call sites are placeholders where behaviour was removed or never added.
 */
void player_actor_attack_noop(s32 ignoredValue) {}
