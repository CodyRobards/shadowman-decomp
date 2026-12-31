extern void reset_node_graph_state(void);
extern s32 allocate_node_distance_buckets(void);
extern s32 load_level_nodes(s32, s16);

/**
 * Sets up the level's node graph for pathfinding: resets any previous graph, loads the level's node
 * file, and allocates the node distance buckets. On any failure the graph is reset again and 0 is
 * returned; returns 1 on success.
 */
s32 init_level_node_graph(s32 levelResourceBase, s16 nodeFileId) {
    reset_node_graph_state();
    if (load_level_nodes(levelResourceBase, nodeFileId) != 0) {
        if (allocate_node_distance_buckets() != 0) {
            return 1;
        }
    }
    reset_node_graph_state();
    return 0;
}

