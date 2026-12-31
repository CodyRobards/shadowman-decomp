extern s32 gNodeSearchGoal;
extern s32 gPendingNodeGoal;
extern s16 pick_neighbor_closest_to_goal(s16);

s16 find_next_node_toward_goal(s16 arg0, s16 arg1) {
    if (gNodeSearchGoal != arg1) {
        if (gPendingNodeGoal == -1) {
            gPendingNodeGoal = arg1;
        }
        return -1;
    }
    if (arg0 >= 0)
    {
    return pick_neighbor_closest_to_goal(arg0);
    }
    return -1;
}

