typedef struct { u8 r, g, b, a; } Col9374;
typedef struct { s32 f0; s32 f4; } Tex9374;
typedef struct { s32 f0; f32 f4; s32 f8; Tex9374 *fC; u8 pad10[0x5B]; u8 f6B; u8 pad6C[0x20]; s32 f8C; } S9374;
extern S9374 gLevelGaugeState;
extern f32 screenScaleX;
extern f32 screenScaleY;
extern u8 menuFont[], D_20E204[];
extern void queue_sprite_quad(f32, f32, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
s32 sprintf(void *, void *, ...);
extern void draw_text(void *, void *, s32, s16, s32, Col9374, f32, f32);

s32 func_80269374(void) {
    u8 buf[0x18];
    Col9374 col;
    f32 off = *(f32 *)0x20E20C;

    *(u32 *)&col = gLevelGaugeState.f6B | 0x80808000;
    queue_sprite_quad(*(f32 *)0x20E210, gLevelGaugeState.f4 + off, 0.0f, 0.0f, screenScaleX, screenScaleY, 0x18, 0x18,
        gLevelGaugeState.fC->f4 + 0x200, gLevelGaugeState.fC->f4, 0, 1, col.r, col.g, col.b, col.a);
    sprintf(buf, D_20E204, gLevelGaugeState.f8C);
    draw_text(menuFont, buf, 0x1A, gLevelGaugeState.f4 + off + *(f32 *)0x20E214, 0, col, *(f32 *)0x20E218, *(f32 *)0x20E218);
    return 1;
}

