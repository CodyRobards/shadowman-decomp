void func_802428D8(void);
void func_802427E8(void);
void func_8026C95C(s32, s32, s32, s32, s32, void *, void *, s32, s32, f32, f32, f32);
extern s32 D_8005276C;
extern char D_8007DB78[];
extern char D_80030FA8[];
extern char D_80030FB4[];
void func_8026B858(s32 arg0)
{
  char *__base_D_8007DB78;
  struct 
  {
    s32 a;
    f32 b;
    f32 c;
  } sp;
  s32 kind;
  char *ent;
  f32 t;
  u32 w;
  do
  {
    func_802428D8();
    __base_D_8007DB78 = D_8007DB78;
    ent = __base_D_8007DB78 + (arg0 * 0x10);
    sp.a = 0;
    sp.b = *((f32 *) ((__base_D_8007DB78 + (arg0 * 0x10)) + 0x70));
    sp.c = (arg0 == 0) ? (*((f32 *) 0x0020E344)) : (*((f32 *) 0x0020E348));
    kind = (!(arg0 != 0)) ? (9) : (0xD);
    t = (*((f32 *) ((__base_D_8007DB78 + (arg0 * 0x10)) + 0x6C))) * (*((f32 *) 0x0020E34C));
    if ((*((f32 *) 0x0020E350)) <= t)
    {
      w = ((u32) ((s32) (t - (*((f32 *) 0x0020E350))))) | 0x80000000;
    }
    else
    {
      w = (u32) ((s32) t);
    }
  }
  while (0);
  do
  {
    func_8026C95C(9, 0, 0x13, 0, kind, &sp, D_80030FA8, w & 0xFF, 6, 0.0f * 1.0f, ((f32) D_8005276C) + ((f32) D_8005276C), *((f32 *) ((__base_D_8007DB78 + (arg0 * 0x10)) + 0x78)));
  }
  while (0);
  sp.b = -sp.b;
  t = (*((f32 *) ((__base_D_8007DB78 + (arg0 * 0x10)) + 0x6C))) * (*((f32 *) 0x0020E354));
  if ((*((f32 *) 0x0020E358)) <= t)
  {
    w = ((u32) ((s32) (t - (*((f32 *) 0x0020E358))))) | 0x80000000;
  }
  else
  {
    w = (u32) ((s32) t);
  }
  func_8026C95C(9, 0, 0x13, 0, kind, &sp, D_80030FB4, w & 0xFF, 6, *((f32 *) 0x0020E35C), ((f32) D_8005276C) + ((f32) D_8005276C), *((f32 *) ((__base_D_8007DB78 + (arg0 * 0x10)) + 0x78)));
  func_802427E8();
}

