s32 func_80269224();
s32 func_80269278();
s32 func_80269998();
s32 func_80269A9C();
s32 func_80269BA0();
s32 func_8026A5E8(f32, f32, s32 *, s32 *, s32, s32, s32);
extern s32 D_8002C240;
extern u8 D_800756A0[];
extern s32 D_80075AA8;
struct __rows_D_800756A0_200 { struct { char p0[0x3e]; s16 m3e; char p40[0x1c0]; } e[1]; };
s32 func_802690B4(void)
{
  f32 temp_fv0;
  f32 temp_fv0f;
  s32 var_v0;
  s32 *blk;
  f32 temp;
  func_80269224();
  func_80269998();
  func_80269A9C();
  func_80269BA0();
  ((struct __rows_D_800756A0_200 *) D_800756A0)->e[D_8002C240].m3e = 0;
  blk = &D_80075AA8;
  if (blk[0x7C / 4] != 0)
  {
    if (blk[0x7C / 4] == blk[0x78 / 4])
    {
      func_80269278(&D_80075AA8);
    }
  }
  temp = ((f32) blk[0x68 / 4]) * (*((f32 *) 0x20E1F8));
  temp_fv0 = temp;
  temp_fv0f = *((f32 *) 0x20E1FC);
  if (!(temp_fv0f <= temp_fv0))
  {
    var_v0 = ((s32) temp_fv0) & 0xFF;
  }
  else
  {
    var_v0 = (((s32) (temp_fv0 - temp_fv0f)) | 0x80000000) & 0xFF;
  }
  func_8026A5E8(*((f32 *) (((s8 *) blk) + 0)), *((f32 *) (((s8 *) blk) + 4)), blk, blk, 0x40, 0x40, var_v0);
  return 1;
}
