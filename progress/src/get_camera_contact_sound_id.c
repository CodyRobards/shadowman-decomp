extern s32 is_camera_underwater(void);
extern u8 *D_8006A5A0;
extern u8 gContactCategoryTable[];

/**
 * Returns the sound id to play for the camera's current contact: 0x12F while the camera is underwater,
 * otherwise 0x1F0/0x1F1/0x1F2 depending on the contact category looked up from the pointed-to object's
 * second byte, or -1 when there is no contact or the category has no sound.
 */
s32 get_camera_contact_sound_id(void)
{
  u8 contactCategory;
  if (is_camera_underwater() != 0)
  {
    return 0x12F;
  }
  if (D_8006A5A0 != NULL)
  {
    contactCategory = gContactCategoryTable[D_8006A5A0[2]];
    if (contactCategory == 2)
    {
      return 0x1F0;
    }
    if (contactCategory == 3)
    {
      return 0x1F2;
    }
    if (contactCategory == 1 || contactCategory == 0xC)
    {
      return 0x1F1;
    }
    return -1;
  }
  return -1;
}

