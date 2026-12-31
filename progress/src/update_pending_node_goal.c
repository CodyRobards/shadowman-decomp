extern s32 gPendingNodeGoal;
extern s32 gNodeSearchGoal;
extern s16 gCameraGoalNode;
extern void update_camera_goal_node(void);
extern s32 get_node_count(void);
extern void build_node_distances_from_goal(s16, s32);

/**
 * Each frame, if no node goal is pending (-1), picks the camera's goal node. If that pending node is
 * still within the node count, rebuilds BFS distances from it (depth 0x23), publishes it as
 * gNodeSearchGoal, and clears the pending slot; a stale out-of-range pending node is simply discarded.
 */
void update_pending_node_goal(void) {
    if (gPendingNodeGoal == -1) {
        update_camera_goal_node();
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

