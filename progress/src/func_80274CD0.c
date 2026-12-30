extern s32 D_80031200;
extern s32 D_800311FC;
extern s16 gCameraGoalNode;
extern void func_8027035C(void);
extern s32 get_node_count(void);
extern void build_node_distances_from_goal(s16, s32);

void func_80274CD0(void) {
    if (D_80031200 == -1) {
        func_8027035C();
        D_80031200 = gCameraGoalNode;
    }
    if (D_80031200 >= 0) {
        if (get_node_count() < D_80031200) {
            D_80031200 = -1;
        } else {
            build_node_distances_from_goal(((s16 *)&D_80031200)[1], 0x23);
            D_800311FC = D_80031200;
            D_80031200 = -1;
        }
    }
}

