typedef struct 
{
  s32 x;
  s32 y;
  s32 z;
} Words3;
extern u32 D_80036E08;
extern char D_8007BBD0[];
extern s32 D_8007BD3C;
extern Words3 D_8007BD50;
extern char *D_8007BD6C;
inline static char *inline_fn(char *arg0, u32 arg1)
{
  return arg0 + (arg1 * 0x24);
}

void func_802A793C(s32 arg0, char *arg1)
{
  char *src;
  u32 i;
  f32 dx;
  f32 dy;
  f32 dz;
  src = D_8007BD6C;
  if ((*((f32 *) (src + 0x30))) != 0.0f)
  {
    dx = (*((f32 *) (arg1 + 0x24))) - (*((f32 *) (src + 0x54)));
    dy = (*((f32 *) (arg1 + 0x28))) - (*((f32 *) (src + 0x58)));
    dz = (*((f32 *) (arg1 + 0x2C))) - (*((f32 *) (src + 0x5C)));
    if ((((dx * dx) + (dy * dy)) + (dz * dz)) < ((*((f32 *) (src + 0x24))) * (*((f32 *) (src + 0x24)))))
    {
      D_8007BD50 = *((Words3 *) (src + 0x54));
      D_8007BD3C = 0; i = D_80036E08;
      if (i < 10)
      {
        char *elem = inline_fn(D_8007BBD0, i);
        *((s8 *) (elem + 0)) = 2;
        *((Words3 *) (elem + 0xC)) = *((Words3 *) (src + 0x54));
        D_80036E08 = D_80036E08 + 1;
        *((s32 *) ((D_8007BBD0 + (i * 0x24)) + 0x18)) = arg0;
        *((s32 *) (elem + 0x1C)) = 0;
      }
    }
  }
}

