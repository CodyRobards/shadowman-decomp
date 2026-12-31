extern void reset_node_graph_state(void);
extern s32 allocate_node_distance_buckets(void);
extern s32 load_level_nodes(s32, s16);

s32 func_8029225C(s32 arg0, s16 arg1) {
    reset_node_graph_state();
    if (load_level_nodes(arg0, arg1) != 0) {
        if (allocate_node_distance_buckets() != 0) {
            return 1;
        }
    }
    reset_node_graph_state();
    return 0;
}

