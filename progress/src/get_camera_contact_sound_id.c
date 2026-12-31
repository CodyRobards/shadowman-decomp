extern s32 is_camera_underwater(void);
extern u8 *D_8006A5A0;
extern u8 gContactCategoryTable[];

s32 get_camera_contact_sound_id(void)
{
  u8 v;
  if (is_camera_underwater() != 0)
  {
    return 0x12F;
  }
  if (D_8006A5A0 != NULL)
  {
    v = gContactCategoryTable[D_8006A5A0[2]];
    if (v == 2)
    {
      return 0x1F0;
    }
    if (v == 3)
    {
      return 0x1F2;
    }
    if (v == 1 || v == 0xC)
    {
      return 0x1F1;
    }
    return -1;
  }
  return -1;
}

