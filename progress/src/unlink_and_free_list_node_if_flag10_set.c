extern void unlink_and_free_list_node(ListLink *);
extern s32 flag_is_set(s32);

/**
 * Destroy-style callback called through a table (no direct callers in the
 * ROM): while global flag 0xA is set, unlink the node from its list and
 * free it; when the flag is clear, leave the node alone.
 */
void unlink_and_free_list_node_if_flag10_set(ListLink *node) {
    if (flag_is_set(0xA) != 0) {
        unlink_and_free_list_node(node);
    }
}
