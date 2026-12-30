typedef struct { u8 r, g, b, a; } Col9604;
typedef struct { s32 f0; s32 f4; s32 f8; } Tex9604;
typedef struct { s32 f0; f32 f4; s32 f8; Tex9604 *fC; u8 pad10[0x5B]; u8 f6B; u8 pad6C[0x18]; s32 f84; } S9604;
extern S9604 gLevelGaugeState;
extern f32 screenScaleX;
extern f32 screenScaleY;
extern u8 menuFont[], D_20E22C[];
extern void queue_sprite_quad(f32, f32, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
s32 sprintf(void *, void *, ...);
extern void draw_text(void *, void *, s32, s16, s32, Col9604, f32, f32);

s32 func_80269604(void) {
    u8 buf[0x18];
    Col9604 col;
    f32 off = *(f32 *)0x20E234;

    *(u32 *)&col = gLevelGaugeState.f6B | 0x80808000;
    queue_sprite_quad(*(f32 *)0x20E238, gLevelGaugeState.f4 + off, 0.0f, 0.0f, screenScaleX, screenScaleY, 0x18, 0x18,
        gLevelGaugeState.fC->f8 + 0x200, gLevelGaugeState.fC->f8, 0, 1, col.r, col.g, col.b, col.a);
    sprintf(buf, D_20E22C, gLevelGaugeState.f84);
    draw_text(menuFont, buf, 0x4A, gLevelGaugeState.f4 + off + *(f32 *)0x20E23C, 0, col, *(f32 *)0x20E240, *(f32 *)0x20E240);
    return 1;
}

