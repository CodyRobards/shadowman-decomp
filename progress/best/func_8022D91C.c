extern u16 D_8002C110;
extern u16 D_8002C112;
extern void *D_8002D210;
typedef struct { s16 f0; s16 f2; s16 f4; s16 f6; s16 f8; s16 fA; s16 fC; s16 fE; s16 f10; } Cfg;
extern Cfg D_800597B0;
void func_8022D91C(s32 arg0, s32 arg1, s32 arg2, s32 arg3)
{
  volatile s32 *p = D_8002D210;
  u16 tmp[4];
  s32 x = -(arg0 + D_800597B0.fA);
  s32 y = -(arg1 + D_800597B0.fC);
  s32 z = -(arg2 + D_800597B0.fE);
  s32 w = -(arg3 + D_800597B0.f10);
  s32 oldx = p[7];
  s32 oldy = p[12];
  s32 oldz = p[17];
  s32 nx = ((((oldx >> 16) + (z / 2)) - x) << 16) | (((oldx + (z * 2)) - x) & 0xffff);
  s16 left = (((u16) oldy) + (w / 2)) - y;
  s16 right = (((u16) oldy) + (w * 2)) - y;
  s16 top = (((u16) oldz) + (w / 2)) - y;
  s16 bottom = (((u16) oldz) + (w * 2)) - y;
  s32 width = (((((s32) (D_8002C112 - 6)) << 11) / ((s16) (right - left))) & 0xffff) | (p[11] & 0xffff0000);
  s32 height = ((s32) (D_8002C110 << 10)) / ((s16) (nx - (nx >> 16)));
  s16 a = right - 3;
  s16 b = bottom - 3;
  tmp[0] = left; tmp[1] = right; tmp[2] = top; tmp[3] = bottom;
  if (right < a) { right = (u16) oldy; }
  if (top < b) { bottom = (u16) oldz; }
  if (((s16) ((char) oldx)) < ((s16) nx)) { nx &= 0xffff0000; nx = nx | (oldx & 0xffff); }
  p[11] = width; p[16] = width; p[12] = left; p[10] = 0; p[15] = D_8002C110 * 2; p[2] = D_8002C110; p[8] = height; p[7] = nx; p[17] = top;
}
