#define sp10 (*(f32*)(sp+0x10))
#define sp14 (*(f32*)(sp+0x14))
#define sp18 (*(s32*)(sp+0x18))
#define sp20 (*(f32*)(sp+0x20))
#define sp24 (*(f32*)(sp+0x24))
#define sp28 (*(f32*)(sp+0x28))
f32 func_8011B7E0(f32, f32);
s32 func_8011BA20(f32 *, s32, s32);
extern s32 D_800458F0;
extern s32 D_80052770;
extern s32 D_8007555C;
extern s32 D_80075518;
extern s32 D_80075568;
extern void *D_8007BDF0;
extern void *D_8007BE2C;
typedef struct 
{
  char pad0[0x2C];
  f32 m2C;
} Rec_func_802BCB58_a;
inline static char *inline_fn()
{
  return (char *) (&D_80052770);
}

inline static char *inline_fn2(s32 *arg0)
{
  return (char *) arg0;
}

void func_802BCB58(void)
{
    f32 __repair_pin_0 = 0.0f;
  u8 sp[72];
  f32 *p;
  f32 t0;
  f32 t1;
  f32 t2;
  f32 t3;
  f32 t4;
  f32 t5;
  s32 i;
  void **vp;
  void *a;
  void *b;
  void *c;
  void *d;
  do
  {
    func_8011BA20(&sp10, 0, 0xC);
    if (NULL != D_8007BDF0)
    {
      if (D_8007BDF0 == D_8007BE2C)
      {
        f32 t0_a1;
        if (D_800458F0 != 0)
        {
          goto block_3;
        }
        t0_a1 = (*((f32 *) (inline_fn2(D_8007BDF0) + 0))) - (*((f32 *) (inline_fn2(&D_80075568) + 0x24))); sp20 = t0_a1; t1 = (*((f32 *) (inline_fn2(D_8007BDF0) + 4))) - (*((f32 *) (inline_fn2(&D_80075568) + 0x28))); sp24 = t1; t2 = (*((f32 *) (inline_fn2(D_8007BDF0) + 8))) - (*((f32 *) (inline_fn2(&D_80075568) + 0x2C))); t3 = sqrtf((t0_a1 * t0_a1) + (t2 * t2)); sp28 = t2;
        if (t3 != (__repair_pin_0 = 0.0f))
        {
          t4 = *((f32 *) 0x21808C); sp10 = func_8011B7E0(-t1, t3) * t4;
          if (sp28 != (__repair_pin_0 = 0.0f))
          {
            sp14 = func_8011B7E0(sp20, sp28) * t4;
          }
          else
          {
            sp14 = (f32) ((((f64) sp20) / ((f64) sp28)) * (*((f64 *) 0x218098)));
          }
          if (sp14 < (*((f32 *) 0x2180A0)))
          {
            sp14 += *((f32 *) 0x2180A4);
          }
          if (sp14 > (*((f32 *) 0x2180A8)))
          {
            sp14 -= *((f32 *) 0x2180AC);
          }
          i = 0;
          if ((*((s32 *) (inline_fn2(&D_80052770) + 4))) > 0)
          {
            do
            {
              a = (5 * 0x30) + (*((s32 *) (inline_fn2(&D_80075518) + 0x44))); t5 = ((Rec_func_802BCB58_a *) a)->m2C;
              i++;
              ((Rec_func_802BCB58_a *) a)->m2C = t5 + (((*((f32 *) 0x2180B0)) - t5) * (*((f32 *) 0x2180B4)));
            }
            while (i < (*((s32 *) (inline_fn() + 4))));
          }
          b = (5 * 0x30) + D_8007555C;
          *((f32 *) (inline_fn2(b) + 0x20)) = sp10;
          *((f32 *) (inline_fn2(b) + 0x24)) = sp14;
          *((s32 *) (inline_fn2(b) + 0x28)) = sp18;
        }
      }
      else
      {
        goto block_4;
      }
    }
    else
    {
      goto block_4;
    }
    block_3:
    block_4:
    i = 5 * 0x30;


    c = i + (*((s32 *) (inline_fn2(&D_80075518) + 0x44))); t0 = *((f32 *) (inline_fn2(c) + 0x2C));
  }
  while (0);
  if (t0 != 0.0f)
  {
    *((f32 *) (inline_fn2(c) + 0x2C)) = t0 - (t0 * (*((f32 *) 0x218084))); d = i + (*((s32 *) (inline_fn2(&D_80075518) + 0x44)));
    if (fabsf(*((f32 *) (inline_fn2(d) + 0x2C))) < (*((f32 *) 0x218088)))
    {
      *((f32 *) (inline_fn2(d) + 0x2C)) = 0.0f;
      *((f32 *) (((char *) (i + (*((s32 *) (inline_fn2(&D_80075518) + 0x44))))) + 0x20)) = 0.0f;
      *((f32 *) (((char *) (i + (*((s32 *) (inline_fn2(&D_80075518) + 0x44))))) + 0x24)) = 0.0f;
      *((f32 *) (((char *) (i + (*((s32 *) (inline_fn2(&D_80075518) + 0x44))))) + 0x28)) = 0.0f; vp = (void **) 0x80080000;
      *vp = D_8007BDF0;
    }
  }
  else
  {
    vp = &D_8007BE2C;
    if (D_8007BDF0 != NULL)
    {
      *vp = D_8007BDF0;
    }
  }
}

