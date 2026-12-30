typedef struct { int a, b, c; } V3;
extern V3 gSavedCameraPos;
extern struct { char pad[0x24]; V3 v; } gCamera;
s32 start_screen_fade();
s32 start_level_entry();
extern s8 gAreaId;

void func_802D3C24(void) {
    start_screen_fade(1, 0x20, 0, 0, 0);
    gCamera.v = gSavedCameraPos;
    start_level_entry(gAreaId);
}

