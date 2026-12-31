extern struct { f32 a; f32 b; } gEffectFrameTimes;
extern f32 screenScaleX;
extern f32 screenScaleY;
f32 math_cos(f32);
f32 math_sin(f32);
void queue_sprite_quad(f32, f32, f32, f32, f32, f32, s16, s16, s32, s32, u16, u16, u8, u8, u8, u8);
f32 random_offset(f32);
f32 random_scaled(f32);
typedef struct { u8 pad0[4]; u8 w; u8 h; u8 pad6[6]; s32 data; } Tex_9FE00;
Tex_9FE00 *acquire_object(s32);
extern Tex_9FE00 *gLoadedObject;
extern s32 gOverlayEffectAngle;
typedef struct { f32 x, y; u8 pad8[4]; f32 cx, cy; u8 pad14[0x3C]; f32 total; f32 left; u8 pad58[0x14]; s32 tex; } Obj_9FE00;

/**
 * Effect sprite draw: jitters the sprite centre, counts down its remaining lifetime, and draws it at a
 * position circling the centre (radius proportional to remaining life) with alpha fading in/out over
 * the life, plus a faint jittered ghost pass while young.
 */
void draw_effect_sprite(Obj_9FE00 *o)
{
  u32 alpha;
  f32 fadeT, r, x, y, sx, sy, dx, dy;

  o->x = o->cx + random_offset(4.5f);
  o->y = o->cy + random_offset(4.5f);
  o->left -= gEffectFrameTimes.b;
  if (o->left <= 0.0f) {
    o->left = 0.0f;
  }
  gLoadedObject = acquire_object(o->tex);
  if (gLoadedObject != NULL) {
    fadeT = o->left;
    if (fadeT > 100.0f) {
      fadeT -= 100.0f;
      alpha = 80.0f - fadeT * 0.79999995f;
    } else {
      alpha = fadeT * 0.79999995f;
    }
    r = o->left / o->total * 16.0f;
    x = o->x - math_sin((f32)(gOverlayEffectAngle * 4) * 0.017453294f) * r;
    y = o->y + math_cos((f32)(gOverlayEffectAngle * 4) * 0.017453294f) * r;
    sx = screenScaleX + (f32)(0xA0 / gLoadedObject->w);
    sy = screenScaleY + (f32)(0xA0 / gLoadedObject->h);
    queue_sprite_quad(x - (f32)(gLoadedObject->w >> 1), y - (f32)(gLoadedObject->h >> 1), x, y, sx, sy, gLoadedObject->w, gLoadedObject->h, gLoadedObject->data, 0, 0, 3, 0xFF, 0xFF, 0xFF, alpha);
    if (o->left < 200.0f) {
      dx = random_scaled(0.0625f);
      dy = random_scaled(0.083333336f);
    } else {
      dx = dy = 0.0f;
    }
    queue_sprite_quad(x - (f32)(gLoadedObject->w >> 1), y - (f32)(gLoadedObject->h >> 1), x, y, sx + dx, sy + dy, gLoadedObject->w, gLoadedObject->h, gLoadedObject->data, 0, 0, 3, 0xFF, 0xFF, 0xFF, 0x14);
  }
}
