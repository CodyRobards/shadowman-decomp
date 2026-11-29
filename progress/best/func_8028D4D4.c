void func_8023A0DC(f32, f32, f32, void *, void *);
s32 func_8023E724();
s32 func_802A5EC4();
extern s32 D_217BCC;
extern void *D_8006A4FC;
extern s32 D_80075568;
extern s32 D_8007AF84;
extern void *D_8007AFF8;
void func_8028D4D4(void)
{
  void *p8006A4FC;
  s32 held_D_80075568;
  void *p8006A4FC2;
  s32 sp48[3];
  s32 sp18;
  s32 sp28[3];
  f32 sp38[3];
  s32 sp58;
  f32 temp_fs0f;
  u8 pad[32];
  if (0)
  {
    pad[0] = 0;
  }
  p8006A4FC = D_8006A4FC;
  sp28[0] = 0; sp28[2] = 0; sp48[2] = sp28[0]; sp48[1] = sp28[0]; sp28[1] = (*((f32 *) (((s8 *) p8006A4FC) + 0x1C))) - (*((f32 *) 0x215424));
  sp48[0] = sp28[0];
  func_8023E724(D_8007AF84, 0xF, sp48, &sp58);
  temp_fs0f = *((f32 *) 0x215428);
  p8006A4FC2 = D_8006A4FC;
  func_8023A0DC(sp28[0], sp28[0], temp_fs0f, &sp18, p8006A4FC2 + 0x34);
  held_D_80075568 = (s32) (&D_80075568);
  p8006A4FC = D_8006A4FC;
  sp38[0] = (*((f32 *) (((s8 *) held_D_80075568) + 0x24))) - (*((f32 *) (((s8 *) p8006A4FC) + 0x24)));
  p8006A4FC = D_8006A4FC;
  sp38[1] = ((*((f32 *) (((s8 *) held_D_80075568) + 0x28))) - (*((f32 *) (((s8 *) p8006A4FC) + 0x28)))) - temp_fs0f;
  sp38[2] = (*((f32 *) (((s8 *) held_D_80075568) + 0x2C))) - (*((f32 *) (((s8 *) D_8006A4FC) + 0x2C)));
  func_802A5EC4(&sp58, sp38, &D_217BCC, 0, 1, (s32) (*((u8 *) (((s8 *) D_8007AFF8) + 0x40))));
}

