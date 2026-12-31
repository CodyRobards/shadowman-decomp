/**
 * No-op finishing hook at the end of actor spawning: does nothing.
 * spawn_actor calls it with the new actor's AI state and object
 * (ai, obj), dropping any result, just before returning the AI
 * state after the final update_object_rotation_matrix(obj); the
 * empty body spends no time on the arguments it is handed.
 */
void noop_post_spawn_actor_hook(void *aiState, void *obj) {}
