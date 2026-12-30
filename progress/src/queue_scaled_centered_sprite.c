s32 queue_sprite(s16, s16, s16, s16, s16, s16, s32, s32, s32, s32, s32, s32, s32, u8);
extern f32 screenScaleX; extern f32 screenScaleY; extern f32 gSpritePulseScale;

/**
 * Queues a textured sprite centred on the point (x, y). The on-screen
 * position is scaled by screenScaleX/screenScaleY and the size by those
 * scales plus gSpritePulseScale (a pulsing grow/shrink), then the sprite
 * is offset back by half its size (the constant at 0x20E278) so it stays
 * centred. It is queued opaque white with the given alpha; palette 0
 * selects siz 3, any other palette value siz 1.
 */
void queue_scaled_centered_sprite(f32 x, f32 y, s32 texWidth, s32 texHeight, s32 texture, s32 palette, u8 alpha) {
    f32 screenX, screenY, width, height;
    s32 texWidthFixed = (s32)texWidth << 16;
    s32 texHeightFixed = (s32)texHeight << 16;
    f32 *scaleX = &screenScaleX, *scaleY = &screenScaleY;
    screenX = (x + (f32)(texWidthFixed >> 17)) * *scaleX;
    screenY = (y + (f32)(texHeightFixed >> 17)) * *scaleY;
    width = (f32)(s16)texWidth * (*scaleX + gSpritePulseScale);
    height = (f32)(s16)texHeight * (*scaleY + gSpritePulseScale);
    screenX -= width * *(f32*)0x20E278;
    screenY -= height * *(f32*)0x20E278;
    queue_sprite((s16)screenX, (s16)screenY, (s16)width, (s16)height, (s16)texWidth, (s16)texHeight, texture, palette, 0, palette ? 1 : 3, 255, 255, 255, alpha);
}
