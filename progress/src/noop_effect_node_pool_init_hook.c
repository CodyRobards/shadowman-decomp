/**
 * Empty hook called once at the end of init_effect_node_pool, after
 * the 50-node effect pool is linked into a free list and its fields
 * are zeroed. It does nothing and returns. The identical stub right
 * after it (func_802BA2DC) is called at the end of
 * update_effect_nodes, so the pair looks like init/update hooks
 * whose bodies were emptied out.
 */
void noop_effect_node_pool_init_hook(void) {}
