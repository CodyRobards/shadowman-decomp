s32 func_80230698(void *a, s32 b);
s32 func_80230D28(void *a, s32 b);
extern s32 D_80052764;
extern char D_800598A0[];
inline static s32 inline_fn(char *arg0)
{
  return (s32) (arg0 + 8);
}

void func_80230834(s16 arg0, s32 arg1)
{
  char *base = D_800598A0;
  s32 off = arg0 * 0x28;
  char *p = base + off;
  do { if (!((*((u16 *) p)) & 1)) {
    func_80230698(p, inline_fn(base) + off);
  return;} } while (0);
    *((s32 *) (p + 4)) = D_80052764;
    func_80230D28(p, arg1);
  
}

