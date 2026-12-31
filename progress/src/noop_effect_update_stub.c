/**
 * Empty effect update stub: returns immediately doing nothing.
 * This 2-instruction function sits between handle_spawn_node_contact
 * and decrement_effect_life_until_expired; no direct callers or
 * references were found, so it is likely a placeholder callback
 * slot for an effect with no per-frame update work.
 */
void noop_effect_update_stub(void) {}
