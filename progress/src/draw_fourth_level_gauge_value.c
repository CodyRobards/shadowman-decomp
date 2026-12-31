typedef struct { u8 r, g, b, a; } GaugeColor;
typedef struct { s32 f0; s32 f4; s32 f8; s32 fC; } GaugeTextureInfo;
typedef struct { s32 f0; f32 baseY; s32 f8; GaugeTextureInfo *textureInfo; u8 pad10[0x5B]; u8 alpha; u8 pad6C[0x20]; s32 f8C; s32 gaugeValue; } LevelGaugeState;
extern LevelGaugeState gLevelGaugeState;
extern f32 screenScaleX;
extern f32 screenScaleY;
extern u8 menuFont[], gLevelGaugeValueFormat[];
extern void queue_sprite_quad(f32, f32, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
s32 sprintf(void *, void *, ...);
extern void draw_text(void *, void *, s32, s16, s32, GaugeColor, f32, f32);

/**
 * Draws the fourth (rightmost) level-gauge HUD entry: a 24x24 icon quad
 * (texture offset from textureInfo->fC, plus the 0x200 page offset) and,
 * below it at x=0x62, the +0x90 gauge value formatted with
 * gLevelGaugeValueFormat. The colour is mid-grey with alpha taken from
 * the gauge state's +0x6B byte. Returns 1; called by update_fourth_level_gauge
 * (the gauge timer) while the gauge is visible and its selector is 1.
 */
s32 draw_fourth_level_gauge_value(void) {
    u8 textBuffer[0x18];
    GaugeColor greyColor;
    f32 yOffset = *(f32 *)0x20E244;

    *(u32 *)&greyColor = gLevelGaugeState.alpha | 0x80808000;
    queue_sprite_quad(*(f32 *)0x20E248, gLevelGaugeState.baseY + yOffset, 0.0f, 0.0f, screenScaleX, screenScaleY, 0x18, 0x18,
        gLevelGaugeState.textureInfo->fC + 0x200, gLevelGaugeState.textureInfo->fC, 0, 1, greyColor.r, greyColor.g, greyColor.b, greyColor.a);
    sprintf(textBuffer, gLevelGaugeValueFormat, gLevelGaugeState.gaugeValue);
    draw_text(menuFont, textBuffer, 0x62, gLevelGaugeState.baseY + yOffset + *(f32 *)0x20E24C, 0, greyColor, *(f32 *)0x20E250, *(f32 *)0x20E250);
    return 1;
}
