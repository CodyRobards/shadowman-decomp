typedef struct 
{
  u32 w0;
  u32 w1;
} GfxWords;
GfxWords *load_texture_tile(GfxWords *gdl, u8 size, s32 fmt, void *img, s16 width, s16 height);
extern u16 gScreenWidth;
extern u16 gScreenHeight;
/* Converts a float coordinate to the fixed-point field the RDP wants: below
 * the limit it takes the integer part, at or above the limit it wraps to
 * (f - lim) with bit 31 set. The scale and the limit are ROM constants. */
inline static u32 f2u(f32 f, f32 lim)
{
  u32 r;
  if (!(lim <= f))
  {
    r = (s32) f;
  }
  else
  {
    r = (s32)(f - lim); r = r | 0x80000000;
  }
  return r;
}

/**
 * Appends the commands for one textured rectangle to gdl and returns the
 * command after them. It loads the image into TMEM first, then clips the
 * rectangle to the screen - x0/y0 are pushed up to zero, x1/y1 down to the
 * screen size, the cut-off part being carried into the texture start s/t - and
 * finally writes the rectangle, its texture start and the dsdx/dtdy scale.
 * Every coordinate goes through f2u with its own scale/limit pair of ROM
 * floats. Used by the sprite drawers.
 */
GfxWords *draw_textured_rect(GfxWords *gdl, u8 size, u8 fmt, void *img, s16 width, s16 height, f32 x0, f32 y0, f32 x1, f32 y1, f32 dsdx, f32 dtdy)
{
  f32 s = 0.0f;
  f32 t = 0.0f;
  GfxWords *g; /* unused */
  u32 x1Bits;
  u32 x0Bits;
  u32 hiBits;

  u32 __repair_phase_b;
  u32 fix;
  u32 __repair_phase_b2;
  gdl = load_texture_tile(gdl, size, fmt, img, width, (s16) height);
  if (x0 < 0.0f)
  {
    f32 r = (-x0) / (x1 - x0);
    x0 = 0.0f;
    s = ((f32) width) * r;
  }
  if (y0 < 0.0f)
  {
    f32 r = (-y0) / (y1 - y0);
    y0 = 0.0f;
    t = ((f32) ((s16) height)) * r;
  }
  if (gScreenWidth < x1)
  {
    x1 = gScreenWidth;
  }
  if (gScreenHeight < y1)
  {
    y1 = gScreenHeight;
  }
  /* rectangle: x1/y1 in w0, x0/y0 in w1 */
  {
    GfxWords *_g = gdl++;
    fix = (f2u(x1 * (*((f32 *) 0x2000B4)), *((f32 *) 0x2000B8)) & 0xFFF); x1Bits = fix << 12;
    __repair_phase_b2 = f2u(y1 * (*((f32 *) 0x2000BC)), *((f32 *) 0x2000C0)) & 0xFFF;
    __repair_phase_b2 |= 0xE4000000;
    _g->w0 = x1Bits | __repair_phase_b2;
    fix = (f2u(x0 * (*((f32 *) 0x2000C4)), *((f32 *) 0x2000C8)) & 0xFFF); x0Bits = fix << 12;
    fix = f2u(y0 * (*((f32 *) 0x2000CC)), *((f32 *) 0x2000D0));
    _g->w1 = x0Bits | (fix & 0xFFF);
  }
  /* texture start: s in the high half of w1, t in the low half */
  {
    GfxWords *_g = gdl++;
    _g->w0 = 0xE1000000;
    hiBits = f2u(s * (*((f32 *) 0x2000D4)), *((f32 *) 0x2000D8)) << 16;
    fix = f2u(t * (*((f32 *) 0x2000DC)), *((f32 *) 0x2000E0));
    _g->w1 = hiBits | (fix & 0xFFFF);
  }
  /* texture scale: dsdx in the high half of w1, dtdy in the low half */
  {
    GfxWords *_g = gdl++;
    _g->w0 = 0xF1000000;
    hiBits = f2u(dsdx * (*((f32 *) 0x2000E4)), *((f32 *) 0x2000E8)) << 16;
    __repair_phase_b = f2u(dtdy * (*((f32 *) 0x2000EC)), *((f32 *) 0x2000F0)) & 0xFFFF;
    _g->w1 = hiBits | __repair_phase_b;
  }
  /* closing command */
  {
    GfxWords *_g = gdl++;
    _g->w0 = 0xE0000000;
    _g->w1 = 0;
  }
  return gdl;
}
