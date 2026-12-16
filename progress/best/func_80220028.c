typedef struct 
{
  u32 w0;
  u32 w1;
} GfxWords;
GfxWords *func_8021E3F0(GfxWords *gdl, u8 siz, s32 fmt, void *img, s16 width, s16 height);
extern u16 D_8002C110;
extern u16 D_8002C112;
inline static u32 f2u(f32 f, f32 lim)
{
  u32 r;
  if (!(lim <= f))
  {
    r = (s32) f;
  }
  else
  {
    r = ((s32) (f - lim)) | 0x80000000;
  }
  return r;
}

GfxWords *func_80220028(GfxWords *gdl, u8 siz, u8 fmt, void *img, s16 width, s16 height, f32 x0, f32 y0, f32 x1, f32 y1, f32 dsdx, f32 dtdy)
{
  f32 s = 0.0f;
  f32 t = 0.0f;
  GfxWords *g;
  u32 a_1;
  u32 a_2;
  u32 a_3;
  u32 a_4;
  u32 b;
  gdl = func_8021E3F0(gdl, siz, fmt, img, width, (s16) height);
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
  if (D_8002C110 < x1)
  {
    x1 = D_8002C110;
  }
  if (D_8002C112 < y1)
  {
    y1 = D_8002C112;
  }
  {
    GfxWords *_g = gdl++;
    b = (f2u(x1 * (*((f32 *) 0x2000B4)), *((f32 *) 0x2000B8)) & 0xFFF); a_1 = b << 12;
    b = f2u(y1 * (*((f32 *) 0x2000BC)), *((f32 *) 0x2000C0)) & 0xFFF;
    _g->w0 = a_1 | ((~b & 0xE4000000) | b);
    a_2 = (f2u(x0 * (*((f32 *) 0x2000C4)), *((f32 *) 0x2000C8)) & 0xFFF) << 12;
    b = f2u(y0 * (*((f32 *) 0x2000CC)), *((f32 *) 0x2000D0));
    _g->w1 = a_2 | (b & 0xFFF);
  }
  {
    GfxWords *_g = gdl++;
    _g->w0 = 0xE1000000;
    a_3 = f2u(s * (*((f32 *) 0x2000D4)), *((f32 *) 0x2000D8)) << 16;
    b = f2u(t * (*((f32 *) 0x2000DC)), *((f32 *) 0x2000E0));
    _g->w1 = (b & 0xFFFF) | a_3;
  }
  {
    GfxWords *_g = gdl++;
    _g->w0 = 0xF1000000;
    a_4 = f2u(dsdx * (*((f32 *) 0x2000E4)), *((f32 *) 0x2000E8)) << 16;
    b = f2u(dtdy * (*((f32 *) 0x2000EC)), *((f32 *) 0x2000F0)) & 0xFFFF;
    _g->w1 = a_4 | b;
  }
  {
    GfxWords *_g = gdl++;
    _g->w0 = 0xE0000000;
    _g->w1 = 0;
  }
  return gdl;
}

