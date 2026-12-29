typedef struct { int a, b, c; } V3;
extern V3 D_8007C330;
extern struct { char pad[0x24]; V3 v; } gCamera;
s32 start_screen_fade();
s32 func_802D2B40();
extern s8 gAreaId;

void func_802D3C24(void) {
    start_screen_fade(1, 0x20, 0, 0, 0);
    gCamera.v = D_8007C330;
    func_802D2B40(gAreaId);
}

