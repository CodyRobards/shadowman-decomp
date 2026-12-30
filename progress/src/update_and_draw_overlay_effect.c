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
f32 randomOffset(f32);
f32 randomScaled(f32);
void draw_loaded_object_quad(f32, f32, f32, f32, s32, s32, Color *);
s32 acquireObject(s32);
extern s32 gLoadedObject;
extern f32 screenScaleX;
extern f32 screenScaleY;
extern s32 gOverlayEffectAngle;
extern Color gEffectColors[4];
extern f32 D_8007DB88[2];

void update_and_draw_overlay_effect(Overlay *o) {
    f32 a, w, h, radius, dx, dy, x, y;
    u8 alpha;

    o->x = o->baseX + randomOffset(4.5f);
    o->y = o->baseY + randomOffset(4.5f);
    o->time -= D_8007DB88[1];
    if (o->time <= 0.0f) {
        o->time = 0.0f;
    }
    gLoadedObject = acquireObject(o->texture);
    if (gLoadedObject) {
        w = screenScaleX * 160.0f;
        h = screenScaleY * 160.0f;
        if (o->time < 100.0f) {
            alpha = o->time * 0.79999995f;
        } else if (o->duration - o->time < 100.0f) {
            alpha = (o->duration - o->time) * 0.79999995f;
        } else {
            alpha = 80;
        }
        radius = o->time / o->duration * 16.0f;
        gEffectColors[0].a = gEffectColors[1].a = gEffectColors[2].a = gEffectColors[3].a = alpha;
        { f32 x; f64 y2;
        a = gOverlayEffectAngle * 4;
        a *= 0.017453294f;
        x = o->x - math_sin(a) * radius;
        y2 = o->y;
        a = gOverlayEffectAngle * 4;
        a *= 0.017453294f;
        y2 = y2 + cos(a) * radius;
        draw_loaded_object_quad(x, y2, w, h, 0, 0x86, gEffectColors); }
        gEffectColors[0].a = gEffectColors[1].a = gEffectColors[2].a = gEffectColors[3].a = 20;
        if (o->time < o->duration) {
            dx = randomScaled(20.0f);
            dy = randomScaled(20.0f);
        } else {
            dx = dy = 0.0f;
        }
        { f32 x; f64 y2;
        a = gOverlayEffectAngle * 4;
        a *= 0.017453294f;
        x = o->x + math_sin(a) * radius;
        y2 = o->y;
        a = gOverlayEffectAngle * 4;
        a *= 0.017453294f;
        y2 = y2 - cos(a) * radius;
        draw_loaded_object_quad(x, y2, w + dx, h + dy, 0, 6, gEffectColors); }
    }
}
