extern void func_802920F0(void);
extern s32 allocate_node_distance_buckets(void);
extern s32 load_level_nodes(s32, s16);

s32 func_8029225C(s32 arg0, s16 arg1) {
    func_802920F0();
    if (load_level_nodes(arg0, arg1) != 0) {
        if (allocate_node_distance_buckets() != 0) {
            return 1;
        }
    }
    func_802920F0();
    return 0;
}

