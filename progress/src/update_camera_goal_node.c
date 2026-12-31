extern int gCameraPos;
extern unsigned short D_8007AFFE;
extern unsigned short gCameraGoalNode;
unsigned short find_visible_node_within_range(int *, float);
int update_camera_goal_node(void) {
    short v = find_visible_node_within_range(&gCameraPos, 2000.0f);
    gCameraGoalNode = v;
    if (v < 0) {
        gCameraGoalNode = D_8007AFFE;
    } else {
        D_8007AFFE = v;
    }
    return 1;
}

