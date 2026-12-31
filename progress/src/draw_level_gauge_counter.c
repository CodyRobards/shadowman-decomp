typedef struct { u8 r, g, b, a; } LevelGaugeTint;

typedef struct { s32 texture0; s32 field4; s32 field8; s32 fieldC; } LevelGaugeTextures;

typedef struct {
    s32 field00;
    f32 baseY;
    s32 field08;
    LevelGaugeTextures *textures;
    u8 pad10[0x5B];
    u8 alpha;
    u8 pad6C[0x1C];
    s32 value;
} LevelGaugeDrawState;

extern LevelGaugeDrawState gLevelGaugeState;
extern f32 screenScaleX;
extern f32 screenScaleY;
extern u8 menuFont[], D_20E204[];
extern void queue_sprite_quad(f32, f32, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
s32 sprintf(void *, void *, ...);
extern void draw_text(void *, void *, s32, s16, s32, LevelGaugeTint, f32, f32);

/**
 * Draw one level-gauge HUD counter: a 24x24 icon sprite (texture slot 0
 * of the gauge texture set, with palette texture0 + 0x200) and its count
 * (value at +0x88, formatted with the D_20E204 format string) in the
 * menu font to the icon's right. The tint is mid-grey with the gauge's
 * fading alpha byte (+0x6B). Icon/text positions come from the gauge's
 * baseY plus float constants stored in the overlay data segment at
 * 0x20E21C (y offset), 0x20E220 (icon x), 0x20E224 (extra text y) and
 * 0x20E228 (text scale, x and y). Called by update_second_level_gauge when its
 * gauge mode is 1; always returns 1.
 */
s32 draw_level_gauge_counter(void) {
    u8 textBuffer[0x18];
    LevelGaugeTint tint;
    f32 yOffset = *(f32 *)0x20E21C;

    *(u32 *)&tint = gLevelGaugeState.alpha | 0x80808000;
    queue_sprite_quad(*(f32 *)0x20E220, gLevelGaugeState.baseY + yOffset, 0.0f, 0.0f, screenScaleX, screenScaleY, 0x18, 0x18,
        gLevelGaugeState.textures->texture0 + 0x200, gLevelGaugeState.textures->texture0, 0, 1, tint.r, tint.g, tint.b, tint.a);
    sprintf(textBuffer, D_20E204, gLevelGaugeState.value);
    draw_text(menuFont, textBuffer, 0x32, gLevelGaugeState.baseY + yOffset + *(f32 *)0x20E224, 0, tint, *(f32 *)0x20E228, *(f32 *)0x20E228);
    return 1;
}
