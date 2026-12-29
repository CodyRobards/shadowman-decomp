extern float gWaterLevel;
extern int gCameraInWater;
extern struct { float f; int i; } D_80073348;
void func_802534B0(void) {
    if (D_80073348.i == 1) {
        gCameraInWater = D_80073348.i;
        gWaterLevel = D_80073348.f;
    }
}

