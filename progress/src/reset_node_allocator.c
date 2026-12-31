/* machine draft (m2c) for sn-n64-281 -G0 -mips3 -O2 -mgas -meb -mcpu=VR4300 -mhard-float -mfp64, tried by autopilot */
void clear_free_list_heads(void); /* matched callee */
/**
 * Resets the node allocator by clearing the free-list heads (gFreeListHead and gFreeObjectList) via
 * clear_free_list_heads, discarding the current free-node lists. Called as part of
 * reset_actor_lists_and_object_types when actor/object state is torn down.
 */
void reset_node_allocator(void) {
    clear_free_list_heads();
}

