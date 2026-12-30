extern int gCameraPos;
extern unsigned short D_8007AFFE;
extern unsigned short gCameraGoalNode;
unsigned short func_802761B0(int *, float);
int func_8027035C(void) {
    short v = func_802761B0(&gCameraPos, 2000.0f);
    gCameraGoalNode = v;
    if (v < 0) {
        gCameraGoalNode = D_8007AFFE;
    } else {
        D_8007AFFE = v;
    }
    return 1;
}

