extern char D_80075518[];
extern f32 D_8007558C;
s32 func_8010EBD4();
s32 func_8010ED48(s32, s32, f32);

int func_8010EE1C(s32 arg0, s32 arg1, s32 arg2)
{
  f32 sp10[3];
  char sp20[0x68];
  s32 cnt;
  s32 v0;
  char *p;
  char *b;

  func_8010EBD4(arg0, arg1, arg2, sp20);
  if (func_8010ED48(sp20, &D_8007558C, 100.0f) & 0xFF) {
    { b = D_80075518; }
    cnt = *(s16 *)(b + 0x3E);
    do { do { { p = *(char **)(b + 0x40) + 0x2C; } } while (0); } while (0);
    loop_goto_1:
    if (cnt != 0)
    {
      { cnt -= 1; }
      v0 = cnt;
      sp10[0] = *(f32 *)(p - 8);
      sp10[1] = *(f32 *)(p - 4);
      sp10[2] = *(f32 *)(p + 0);
      if (func_8010ED48(sp20, sp10, 18.0f) & 0xFF) {
        return v0;
      }
      p += 0x40;
        goto loop_goto_1;
    }
  }
  return -1;
}
