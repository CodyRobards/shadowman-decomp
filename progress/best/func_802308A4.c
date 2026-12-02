s32 func_802309B8();
s32 func_80230D28();
s32 func_8023B8B8();
extern char D_8004ADE8[];
extern s32 D_80052764;
extern char D_800598A0[];
void func_802308A4(s32 arg0_in, s32 *arg1)
{
  s16 idx;
  char *temp_s0;
  idx = (s16) arg0_in;
  temp_s0 = D_800598A0; temp_s0 += idx * 0x28;
  if ((*((u16 *) temp_s0)) & 1)
  {
    func_80230D28(temp_s0, arg1);
    *arg1 = *((s32 *) (temp_s0 + 8));
    *((s32 *) (temp_s0 + 4)) = D_80052764;
    return;
  }
  for (;;)
  {
    func_80230D28(temp_s0, arg1);
    func_8023B8B8(D_8004ADE8, idx, -1, arg1, 0, ((idx + 0x1F4) << 8) | 3);
    if (!(!(*arg1)))
    {
 do { break; } while (0);
    }
    if ((!(func_802309B8() & 0xFF)) || ((*((u16 *) temp_s0)) & 1))
    {
      return;
    }
  }

  *((s32 *) (temp_s0 + 4)) = D_80052764;
  *((u16 *) temp_s0) |= 3;
}
