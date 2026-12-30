typedef struct {
    s16 angle;
    f32 phaseX;
    f32 phaseY;
    u8 mode[4];
} State_421A4;
typedef struct {
    u8 pad0[4];
    u8 ampX;
    u8 ampY;
} Param_421A4;
f32 math_sin(f32);
extern State_421A4 gPaletteAnimState;
extern s32 gFrameTicks;
extern s16 D_8002C290, D_8002C292;
extern f32 gFrameDelta;

void func_802421A4(u8 arg0, Param_421A4 *arg1) {
    switch (gPaletteAnimState.mode[arg0]) {
    case 0:
        D_8002C290 = math_sin(gPaletteAnimState.phaseX) * (arg1->ampX << 6);
        D_8002C292 = math_sin(gPaletteAnimState.phaseY) * (arg1->ampY << 6);
        break;
    case 1:
        D_8002C290 = 0;
        D_8002C292 = gPaletteAnimState.angle * *(f32 *)0x2027B8 * arg1->ampY;
        break;
    }
    gPaletteAnimState.angle -= gFrameTicks * 8;
    if (gPaletteAnimState.angle < 0) {
        gPaletteAnimState.angle += 0x1000;
    }
    gPaletteAnimState.phaseX += gFrameDelta * *(f32 *)0x2027BC;
    gPaletteAnimState.phaseY += gFrameDelta * *(f32 *)0x2027C0;
}
