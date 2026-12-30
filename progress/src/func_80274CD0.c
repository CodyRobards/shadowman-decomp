extern s32 gPendingNodeGoal;
extern s32 gNodeSearchGoal;
extern s16 gCameraGoalNode;
extern void func_8027035C(void);
extern s32 get_node_count(void);
extern void build_node_distances_from_goal(s16, s32);

void func_80274CD0(void) {
    if (gPendingNodeGoal == -1) {
        func_8027035C();
        gPendingNodeGoal = gCameraGoalNode;
    }
    if (gPendingNodeGoal >= 0) {
        if (get_node_count() < gPendingNodeGoal) {
            gPendingNodeGoal = -1;
        } else {
            build_node_distances_from_goal(((s16 *)&gPendingNodeGoal)[1], 0x23);
            gNodeSearchGoal = gPendingNodeGoal;
            gPendingNodeGoal = -1;
        }
    }
}

