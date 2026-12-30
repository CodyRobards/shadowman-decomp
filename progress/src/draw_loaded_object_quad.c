s32 queue_sprite_quad(f32, f32, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void *gLoadedObject;
inline static s32 inline_fn(u8 *arg0)
{
  return arg0[5];
}

/**
 * Queues one frame of the loaded object (the 16-byte record frameIndex in
 * gLoadedObject, width at +4 and height at +5) as a sprite quad centred at
 * (centerX, centerY) and scaled to quadWidth x quadHeight screen units. The
 * source size passed to queue_sprite_quad is the base frame's width/height,
 * the texture is the word at +0xC of the loaded object, palette 0 and
 * texture format 3, tinted with the RGBA bytes at color[0..3]. Does nothing
 * when no object is loaded; arg5 is supplied by callers but unused here.
 */
void draw_loaded_object_quad(f32 centerX, f32 centerY, f32 quadWidth, f32 quadHeight, u8 frameIndex, s32 arg5, void *color)
{
  u8 *frame;
  s32 halfWidth;
  s32 halfHeight;
  if (gLoadedObject != NULL)
  {
    frame = ((u8 *) gLoadedObject) + (frameIndex * 0x10);
    halfWidth = frame[4] >> 1;
    halfHeight = frame[5] >> 1;
    queue_sprite_quad(centerX - ((f32) halfWidth), centerY - ((f32) halfHeight), centerX, centerY, quadWidth / ((f32) frame[4]), quadHeight / ((f32) inline_fn(frame)), ((u8 *) gLoadedObject)[4], ((u8 *) gLoadedObject)[5], *((s32 *) (((u8 *) gLoadedObject) + 0xC)), 0, 0, 3, ((u8 *) color)[0], ((u8 *) color)[1], ((u8 *) color)[2], ((u8 *) color)[3]);
  }
}
