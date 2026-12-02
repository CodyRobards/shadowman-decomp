extern f32 D_8007558C;
extern f32 D_80075590;
extern f32 D_80075594;
u32 func_80113AD0(void);
void func_8023A0DC(f32, f32, f32, void *, void *);
f32 func_802759C4(void);
void func_802A1A98(f32 *, f32 *, f32 *, s32, f32, f32, s32);
void func_802A5EC4(f32 *, f32 *, void *, s32, s32, s32);
extern void *D_8006A4FC;
extern void *D_8007AFF8;
extern char D_80075568[];
extern char D_217BAC[];
void func_802866B0(s32 arg0, f32 arg1)
{
    char *__base_D_80075568;
  f32 a[3];
  f32 b[3];
  f32 c[3];
  f32 t;
  s32 zero = 0;
  f32 *p = (f32 *) D_8006A4FC;
  f32 temp;
  t = ((f32 *) D_8006A4FC)[7] - (*((f32 *) 0x214F70));
  func_8023A0DC(0.0f, 37.25f, 0.0f, a, ((char *) D_8006A4FC) + 0x34);
  a[0] += ((f32 *) D_8006A4FC)[9];
  a[1] += ((f32 *) D_8006A4FC)[10] + arg1;
  a[2] += ((f32 *) D_8006A4FC)[11];
  c[0] = (c[1] = (c[2] = 0.0f));
  func_802A1A98(a, b, c, 0x26, *((f32 *) 0x214F74), *((f32 *) 0x214F78), 0);
  do
  {
    t = (f32) (((long) (func_80113AD0() % 60)) + 1);
    zero = func_80113AD0() % 60;
  }
  while (0);
  __base_D_80075568 = D_80075568;
  temp = (*((f32 *) (__base_D_80075568 + 0x24))) - ((f32 *) D_8006A4FC)[9];
  t -= *((f32 *) 0x214F7C);
  b[0] = temp + t;
  b[1] = (((*((f32 *) (__base_D_80075568 + 0x28))) - ((f32 *) D_8006A4FC)[10]) - (*((f32 *) 0x214F80))) + (((f32) (zero + 1)) - (*((f32 *) 0x214F7C)));
  b[2] = ((*((f32 *) (__base_D_80075568 + 0x2C))) - ((f32 *) D_8006A4FC)[11]) - t;
  b[1] = func_802759C4();
  func_802A5EC4(a, b, D_217BAC, 0, 1, *((u8 *) (((char *) D_8007AFF8) + 0x40)));
}

