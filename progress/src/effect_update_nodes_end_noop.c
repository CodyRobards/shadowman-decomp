/**
 * Empty end-of-list stub for update_effect_nodes. The effect-node walk calls
 * it once it has finished dispatching every node (and immediately if the
 * effect node list is empty); it returns without doing anything, so it is a
 * placeholder hook where post-update behaviour would have gone.
 */
void effect_update_nodes_end_noop(void) {}
