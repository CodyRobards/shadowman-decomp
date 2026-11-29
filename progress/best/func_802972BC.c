extern s32 D_8006A588;
extern s32 D_80036C90;
extern f32 D_8007DB78[];
void func_802403D4(f32 *, f32 *, f32);
void func_80296F90(void *, s32);
typedef struct 
{
  f32 m0;
  f32 m4;
  f32 m8;
  char padC[0xC];
  f32 m18;
  f32 m1C;
  f32 m20;
  char pad24[0x24];
  s32 m48;
} Rec_func_802972BC_arg0;
typedef struct 
{
  f32 a;
  f32 b;
  f32 c;
} Vec3;
inline static f32 inline_fn(Vec3 arg0)
{
  return arg0.a;
}

void func_802972BC(Rec_func_802972BC_arg0 *arg0)
{
  Vec3 v10;
  Vec3 v20;
  f32 *p;
  f32 k;
  v10 = *((Vec3 *) (&arg0->m0));
  do
  {
    k = ((f32 *) (p = &D_8007DB78[0]))[5];
    v20.a = inline_fn(v10) + (arg0->m18 * k);
    v20.b = v10.b + (arg0->m1C * k);
    v20.c = v10.c + (arg0->m20 * k);
    func_802403D4((f32 *) (&v10), (f32 *) (&v20), 1.0f);
    if (D_8006A588 == 1)
    {
      if (arg0->m48 == ((s32) (&D_80036C90)))
      {
        func_80296F90(arg0, 0);
        k = *((f32 *) 0x80080014);
      }
    }
    else
    {
      arg0->m0 = (arg0->m18 * k) + arg0->m0;
    }
    arg0->m4 = arg0->m4 + (arg0->m1C * k);
  }
  while (0 != 0);
  arg0->m8 = arg0->m8 + (arg0->m20 * k);
}

