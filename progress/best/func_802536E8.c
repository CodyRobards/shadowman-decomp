extern volatile unsigned char jtbl_203380;
s32 *func_802536E8(void *arg0)
{
  u32 temp_v1;
  s32 *temp;
  temp_v1 = *(*((u32 **) (((char *) (*((s32 **) (((char *) arg0) + 8)))) + 0x6C)));
  if (temp_v1 >= 5U)
  {
    return &jtbl_203380;
  }
  temp = (s32 *) ((temp_v1 * 4) + (&jtbl_203380));
  return *temp;
}

