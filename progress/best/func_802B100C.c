s32 func_8025DD7C();
s32 func_80296738();
s32 func_802968C0();
s32 func_802A5D00();
f32 func_802A65D0(void *, f32, f32);
extern s32 D_8002C7B4;
void func_802B100C(void *arg0)
{
  char sp10[0x18];
  f32 sp28[7];
  u8 sp44[0x2C];
  s32 sp74[3];
  volatile char sp80;
  short sp90;
  s32 sp34[3];
  f32 fz;
  s32 temp;
  s32 temp2;
  fz = 0.0f;
  sp90 = func_80296738(D_8002C7B4);
  temp = *((s32 *) (0x54 + ((char *) arg0)));
  temp2 = *((s32 *) (((char *) arg0) + 0x58));
  if (sp90 == 0)
  {
    return;
  }
  sp34[2] = *((s32 *) (((char *) arg0) + 0x5C));
  do { sp34[0] = temp; } while (0);
  do
  {
    sp34[1] = temp2;
  }
  while (0);
  sp74[0] = func_802968C0(0x17);
  sp28[2] = 0.0f;
  sp28[0] = fz;
  sp74[1] = 0;
  sp74[2] = 0;
  sp80 = 0xFF;
  sp28[1] = *((f32 *) 0x21690C);
  sp28[6] = func_802A65D0(arg0, 0.45f, 0.85f);
  func_802A5D00(((char *) arg0) + 0x6C, (s32 *) sp44);
  func_8025DD7C((s32 *) sp10, 2, 6, -1);
}

