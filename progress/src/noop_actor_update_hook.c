/**
 * Does nothing and returns immediately. update_and_draw_actor_entry calls it with the actor state and
 * body right after the per-type update callback, so it is a stubbed-out post-update hook on the actor
 * update path.
 */
void noop_actor_update_hook(void) {}

