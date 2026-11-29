extern s32 D_800619D4;

s32 func_80225484(void *arg0, void *arg1)
{
  u8 *v1;
  u8 *a2;
  u8 *v1b;
  f32 x0, y0, x1, y1;
  s32 r;
  int temp;

  v1 = *(u8 **)((char *)arg0 + 0x20) + *(u16 *)((char *)arg1 + 6) * 6;
  temp = *(u16 *)(v1 + 0) * 6;
  v1b = (u8 *)(D_800619D4 + *(u16 *)(v1 + 6) * 6);
  x0 = (f32)*(s16 *)(v1b + 0);
  a2 = (u8 *)(D_800619D4 + temp);
  do { do { do { y0 = (f32)*(s16 *)(v1b + 2);
  v1 = (u8 *)(D_800619D4 + *(u16 *)(v1 + 6 + 6) * 6); } while (0); } while (0); } while (0);
  y1 = (f32)*(s16 *)(v1 + 2);
  r = 1;
  x1 = (f32)*(s16 *)(v1 + 0);
  if (!(((x0 - (f32)*(s16 *)(a2 + 0)) * (y1 - y0) - (x1 - x0) * (y0 - (f32)*(s16 *)(a2 + 2))) >= 0.0f)) {
    r = 0;
  }
  return r;
}
