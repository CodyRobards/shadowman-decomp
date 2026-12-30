typedef struct { u8 r, g, b, a; } GaugeColor;
typedef struct { s32 f0; s32 f4; } GaugeTextureInfo;
typedef struct { s32 f0; f32 baseY; s32 f8; GaugeTextureInfo *textureInfo; u8 pad10[0x5B]; u8 alpha; u8 pad6C[0x20]; s32 gaugeValue; } LevelGaugeState;
extern LevelGaugeState gLevelGaugeState;
extern f32 screenScaleX;
extern f32 screenScaleY;
extern u8 menuFont[], gLevelGaugeValueFormat[];
extern void queue_sprite_quad(f32, f32, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
s32 sprintf(void *, void *, ...);
extern void draw_text(void *, void *, s32, s16, s32, GaugeColor, f32, f32);

/**
 * Draws the first level-gauge entry: a 0x18x0x18 icon quad (texture
 * offset from textureInfo->f4, plus the 0x200 page offset) and, below
 * it, gaugeValue formatted with the ROM format at gLevelGaugeValueFormat. The colour
 * is mid-grey with alpha taken from the gauge state's +0x6B byte.
 * Returns 1; called by the gauge timer while the gauge is visible.
 */
s32 draw_first_level_gauge_value(void) {
    u8 textBuffer[0x18];
    GaugeColor greyColor;
    f32 yOffset = *(f32 *)0x20E20C;

    *(u32 *)&greyColor = gLevelGaugeState.alpha | 0x80808000;
    queue_sprite_quad(*(f32 *)0x20E210, gLevelGaugeState.baseY + yOffset, 0.0f, 0.0f, screenScaleX, screenScaleY, 0x18, 0x18,
        gLevelGaugeState.textureInfo->f4 + 0x200, gLevelGaugeState.textureInfo->f4, 0, 1, greyColor.r, greyColor.g, greyColor.b, greyColor.a);
    sprintf(textBuffer, gLevelGaugeValueFormat, gLevelGaugeState.gaugeValue);
    draw_text(menuFont, textBuffer, 0x1A, gLevelGaugeState.baseY + yOffset + *(f32 *)0x20E214, 0, greyColor, *(f32 *)0x20E218, *(f32 *)0x20E218);
    return 1;
}
