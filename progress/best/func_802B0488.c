#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))
#define M2C_ERROR(desc) (0)
#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif
s32 func_8025DD7C();
s32 func_80296738();
s32 func_802968C0();
s32 func_802A5D00();
f32 func_802A65D0(void *, f32, f32);
extern s32 D_8002C7B4;
inline static char *inline_fn(void *arg0)
{
  return (char *) arg0;
}

void func_802B0488(void *arg0)
{
  f32 z = 0.0f;
  char b[0x58];
  f32 a[7];
  s32 t;
  s32 u[3];
  s8 q;
  s32 v;
  s32 r;
  s32 temp;
  r = func_80296738(D_8002C7B4); v = r;
  if (r)
  {
    do
    {
      temp = *((s32 *) (inline_fn(arg0) + 0x58));
    }
    while (0);
    u[0] = *((s32 *) (inline_fn(arg0) + 0x54));
    do
    {
      u[1] = temp; u[2] = *((s32 *) (((char *) arg0) + 0x5c));
    }
    while (0);
    u[0] = func_802968C0(0x17); a[2] = z; a[0] = z; u[2] = 0; u[1] = 0; q = 0xff; a[1] = *((f32 *) 0x216864); a[6] = func_802A65D0(arg0, 1.0f, 0.95f);
    func_802A5D00(inline_fn(arg0) + 0x6c, &t);
    func_8025DD7C((s32 *) b, 2, 4, -1);
  }
}
