typedef struct { u8 r, g, b, a; } Color;
typedef struct { f32 x, y, z; } Vec;
typedef struct {
    f32 x, y, z;
    f32 baseX, baseY, baseZ;
    u8 pad18[0x38];
    f32 duration;
    f32 time;
    u8 pad58[0x14];
    s32 texture;
} Overlay;
f32 math_sin(f32);
f64 cos(f64);
f32 random_offset(f32);
f32 random_scaled(f32);
void draw_loaded_object_quad(f32, f32, f32, f32, s32, s32, Color *);
s32 acquire_object(s32);
extern s32 gLoadedObject;
extern f32 screenScaleX;
extern f32 screenScaleY;
extern s32 gOverlayEffectAngle;
extern Color gEffectColors[4];
extern f32 gEffectFrameTimes[2];

/**
 * Jitters an overlay effect around its base point, counts down its remaining time, then draws the
 * loaded texture twice at opposite points of a growing orbit. Alpha fades in/out at the ends of its
 * life; the second copy is randomly enlarged while the effect is still active.
 */
void update_and_draw_overlay_effect(Overlay *effect) {
    f32 angleRadians, quadWidth, quadHeight, orbitRadius, widthJitter, heightJitter, drawX, drawY;
    u8 alpha;

    effect->x = effect->baseX + random_offset(4.5f);
    effect->y = effect->baseY + random_offset(4.5f);
    effect->time -= gEffectFrameTimes[1];
    if (effect->time <= 0.0f) {
        effect->time = 0.0f;
    }
    gLoadedObject = acquire_object(effect->texture);
    if (gLoadedObject) {
        quadWidth = screenScaleX * 160.0f;
        quadHeight = screenScaleY * 160.0f;
        if (effect->time < 100.0f) {
            alpha = effect->time * 0.79999995f;
        } else if (effect->duration - effect->time < 100.0f) {
            alpha = (effect->duration - effect->time) * 0.79999995f;
        } else {
            alpha = 80;
        }
        orbitRadius = effect->time / effect->duration * 16.0f;
        gEffectColors[0].a = gEffectColors[1].a = gEffectColors[2].a = gEffectColors[3].a = alpha;
        { f32 drawX2; f64 drawY2;
        angleRadians = gOverlayEffectAngle * 4;
        angleRadians *= 0.017453294f;
        drawX2 = effect->x - math_sin(angleRadians) * orbitRadius;
        drawY2 = effect->y;
        angleRadians = gOverlayEffectAngle * 4;
        angleRadians *= 0.017453294f;
        drawY2 = drawY2 + cos(angleRadians) * orbitRadius;
        draw_loaded_object_quad(drawX2, drawY2, quadWidth, quadHeight, 0, 0x86, gEffectColors); }
        gEffectColors[0].a = gEffectColors[1].a = gEffectColors[2].a = gEffectColors[3].a = 20;
        if (effect->time < effect->duration) {
            widthJitter = random_scaled(20.0f);
            heightJitter = random_scaled(20.0f);
        } else {
            widthJitter = heightJitter = 0.0f;
        }
        { f32 drawX2; f64 drawY2;
        angleRadians = gOverlayEffectAngle * 4;
        angleRadians *= 0.017453294f;
        drawX2 = effect->x + math_sin(angleRadians) * orbitRadius;
        drawY2 = effect->y;
        angleRadians = gOverlayEffectAngle * 4;
        angleRadians *= 0.017453294f;
        drawY2 = drawY2 - cos(angleRadians) * orbitRadius;
        draw_loaded_object_quad(drawX2, drawY2, quadWidth + widthJitter, quadHeight + heightJitter, 0, 6, gEffectColors); }
    }
}
