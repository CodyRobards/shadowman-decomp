extern int gCameraPos;
extern unsigned short gLastValidCameraGoalNode;
extern unsigned short gCameraGoalNode;
unsigned short find_visible_node_within_range(int *, float);
/**
 * Refresh the camera's goal node: look for a visible node within 2000.0f of the camera position. If
 * one is found, cache it as the last valid goal node and publish it as gCameraGoalNode; if none is
 * found (negative result), fall back to the last valid goal node. Always returns 1. Called by
 * update_pending_node_goal when no goal search is pending.
 */
int update_camera_goal_node(void) {
    short visibleNode = find_visible_node_within_range(&gCameraPos, 2000.0f);
    gCameraGoalNode = visibleNode;
    if (visibleNode < 0) {
        gCameraGoalNode = gLastValidCameraGoalNode;
    } else {
        gLastValidCameraGoalNode = visibleNode;
    }
    return 1;
}

