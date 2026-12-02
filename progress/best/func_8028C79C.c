s32 func_8023B094(void *);
extern void *D_8006A4FC;
extern void *D_8007AFF8;
extern char jtbl_2153A0;
s32 *func_8028C79C(void)
{
  s32 temp_v1;
  *((f32 *) (((char *) D_8006A4FC) + 0x1C)) = (f32) (*((f32 *) (((char *) D_8007AFF8) + 0xB8)));
  func_8023B094(D_8006A4FC);
  temp_v1 = *((s16 *) (((char *) D_8007AFF8) + 0x9E));
  if (((u32) temp_v1) >= 6U)
  {
    return &jtbl_2153A0;
  }
  return *((s32 *) ((temp_v1 * 4) + (&jtbl_2153A0)));
}

