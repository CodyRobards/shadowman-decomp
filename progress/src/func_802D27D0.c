extern f32 gCameraPosRate;
extern char gScriptQueueState[];

void func_802D27D0(void) {
    char *b = gScriptQueueState;
    *(f32 *)(b + 0x1E8) = *(f32 *)(b + 0x1E8) + (*(f32 *)(b + 0x1F4) - *(f32 *)(b + 0x1E8)) / gCameraPosRate;
    *(f32 *)(b + 0x1EC) = *(f32 *)(b + 0x1EC) + (*(f32 *)(b + 0x1F8) - *(f32 *)(b + 0x1EC)) / gCameraPosRate;
    *(f32 *)(b + 0x1F0) = *(f32 *)(b + 0x1F0) + (*(f32 *)(b + 0x1FC) - *(f32 *)(b + 0x1F0)) / gCameraPosRate;
}

