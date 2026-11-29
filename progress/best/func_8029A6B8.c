extern char D_8007DB78[];
extern char D_80036D58[];
extern char D_80075568[];
void *func_80296BC0(s32, s32, void *);
s32 func_80296CE0(s32);

void *func_8029A6B8(void)
{
  void *v = NULL;
  f32 f;
  char *g;
  s32 a, b, c;
  if (!D_8007DB78[0x21])
  {
    D_8007DB78[0x21] = 1;
    v = func_80296BC0(0, 0, D_80036D58);
    if (v == NULL)
    {
      func_80296CE0(1);
      v = func_80296BC0(0, 0, D_80036D58);
    }
    if (v != NULL)
    {
      do { f = *(f32 *) 0x215AC4;
      g = D_80075568;
      *(s32 *) ((char *) v + 0x28) = 0;
      *(f32 *) ((char *) v + 0x50) = f;
      *(f32 *) ((char *) v + 0x54) = f;
      a = *(s32 *) (g + 0x24);
      b = *(s32 *) (g + 0x28);
      c = *(s32 *) (g + 0x2C);
      *(s32 *) ((char *) v + 0x0) = a;
      *(s32 *) ((char *) v + 0x4) = b; } while (0);
      *(s32 *) ((char *) v + 0x8) = c;
      *((unsigned char *) v + 0x72) |= 8;
    }
  }
  return v;
}
