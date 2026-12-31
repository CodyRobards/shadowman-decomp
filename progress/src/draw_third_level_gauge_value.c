typedef struct { u8 r, g, b, a; } GaugeColor;
typedef struct { s32 f0; s32 f4; s32 f8; } GaugeTextureInfo;
typedef struct { s32 f0; f32 baseY; s32 f8; GaugeTextureInfo *textureInfo; u8 pad10[0x5B]; u8 alpha; u8 pad6C[0x18]; s32 gaugeValue; } LevelGaugeState;
extern LevelGaugeState gLevelGaugeState;
extern f32 screenScaleX;
extern f32 screenScaleY;
extern u8 menuFont[], D_20E22C[];
extern void queue_sprite_quad(f32, f32, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
s32 sprintf(void *, void *, ...);
extern void draw_text(void *, void *, s32, s16, s32, GaugeColor, f32, f32);

/**
 * Draws the third level-gauge HUD entry: a 24x24 icon quad (texture
 * offset from textureInfo->f8, plus the 0x200 page offset) and, below
 * it, gaugeValue formatted with the ROM format at D_20E22C. The colour
 * is mid-grey with alpha taken from the gauge state's +0x6B byte.
 * Returns 1; called by update_third_level_gauge while the gauge is visible.
 */
s32 draw_third_level_gauge_value(void) {
    u8 textBuffer[0x18];
    GaugeColor greyColor;
    f32 yOffset = *(f32 *)0x20E234;

    *(u32 *)&greyColor = gLevelGaugeState.alpha | 0x80808000;
    queue_sprite_quad(*(f32 *)0x20E238, gLevelGaugeState.baseY + yOffset, 0.0f, 0.0f, screenScaleX, screenScaleY, 0x18, 0x18,
        gLevelGaugeState.textureInfo->f8 + 0x200, gLevelGaugeState.textureInfo->f8, 0, 1, greyColor.r, greyColor.g, greyColor.b, greyColor.a);
    sprintf(textBuffer, D_20E22C, gLevelGaugeState.gaugeValue);
    draw_text(menuFont, textBuffer, 0x4A, gLevelGaugeState.baseY + yOffset + *(f32 *)0x20E23C, 0, greyColor, *(f32 *)0x20E240, *(f32 *)0x20E240);
    return 1;
}
