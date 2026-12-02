s32 func_80273FB8(void);
s16 func_802761B0(s32, s32);
s32 func_802776D8(s32);
extern s32 D_80036944;
extern s32 D_8003694C;
extern s32 D_8006A4FC;
extern void *D_8007AFF8;
void func_80277528(s32 arg0)
{
s32 __repair_operand;

  s16 temp_v0;
  s32 var_a1;
  unsigned int var_a1_1;
  s32 temp_v0_3;
  u16 temp_v1;
  void *temp_v0_2;
  s32 temp_copy;
  temp_v0 = func_802761B0(D_8006A4FC + 0x24, 0x44FA0000);
  var_a1 = temp_v0;
  if (var_a1 >= 0)
  {
    if ((*((s16 *) (((char *) D_8007AFF8) + 0x24))) < 0)
    {
      *((s16 *) (((char *) D_8007AFF8) + 0x24)) = temp_v0;
    }
    __repair_operand = D_80036944;
    temp_v0_2 = (var_a1 * 0x34) + __repair_operand;
    *((f32 *) (((char *) D_8007AFF8) + 0x70)) = (f32) (*((f32 *) (((char *) temp_v0_2) + 4)));
    *((f32 *) (((char *) D_8007AFF8) + 0x74)) = (f32) (*((f32 *) (((char *) temp_v0_2) + 8)));
    *((s16 *) (((char *) D_8007AFF8) + 0x16)) = temp_v0;
    *((f32 *) (((char *) D_8007AFF8) + 0x78)) = (f32) (*((f32 *) (((char *) temp_v0_2) + 0xC)));
    *((s16 *) (((char *) D_8007AFF8) + 0x1A)) = temp_v0;
    if ((*((s32 *) (((char *) D_8007AFF8) + 0xC))) == 0)
    {
      var_a1_1 = (s16) (*((s32 *) ((var_a1 * 4) + D_8003694C)));
      if (var_a1_1 == (-1))
      {
        s16 * D_8007AFF8_slot_18 = (s16 *) (((char *) D_8007AFF8) + 0x18);
        s16 * D_8007AFF8_slot_22 = (s16 *) (((char *) D_8007AFF8) + 0x22);
        if ((*((u8 *) (((char *) D_8007AFF8) + 0x40))) != 0x21)
        {
          (*D_8007AFF8_slot_22) = var_a1_1;
          *((s16 *) (((char *) D_8007AFF8) + 0x16)) = var_a1_1;
          *((s16 *) (((char *) D_8007AFF8) + 0x1A)) = var_a1_1;
          (*D_8007AFF8_slot_18) = var_a1_1;
          *((s8 *) (((char *) D_8007AFF8) + 0x4F)) = 0;
          *((s32 *) (((char *) D_8007AFF8) + 0x44)) = (s32) (((*((s32 *) (((char *) D_8007AFF8) + 0x44))) & (~0x800)) & (~0x400));
          *((f32 *) (((char *) D_8007AFF8) + 0x6C)) = *((f32 *) ((f32 *) 0x2142C0));
          goto block_10;
        }
        temp_v1 = (u16) (*((s16 *) (((char *) D_8007AFF8) + 0x24)));
        *((s8 *) (((char *) D_8007AFF8) + 0x4F)) = 6;
        (*D_8007AFF8_slot_18) = (s16) temp_v1;
        (*D_8007AFF8_slot_22) = (s16) temp_v1;
        goto block_8;
      }
    }
    block_8:
    *((s8 *) (((char *) D_8007AFF8) + 0x3C)) = 3;

    *((volatile f32 *) (((char *) D_8007AFF8) + 0x6C)) = *((f32 *) ((f32 *) 0x2142C4));
    temp_v0_3 = ((*((volatile s32 *) (((char *) D_8007AFF8) + 0x44))) & (~0x800)) & (~0x400);
    *((s32 *) (((char *) D_8007AFF8) + 0x44)) = temp_v0_3;
    *((s32 *) (((char *) D_8007AFF8) + 0x44)) = (s32) (temp_v0_3 | 0x40);
    func_802776D8(arg0 & 0xFF);
    return;
  }
  *((s16 *) (((char *) D_8007AFF8) + 0x22)) = -1;
  temp_copy = *((s32 *) (((char *) D_8007AFF8) + 0x44));
  *((f32 *) (((char *) D_8007AFF8) + 0x6C)) = *((f32 *) ((f32 *) 0x2142C8));
  *((s32 *) (((char *) D_8007AFF8) + 0x44)) = (s32) ((temp_copy & (~0x800)) & (~0x400));
  *((s8 *) (((char *) D_8007AFF8) + 0x4F)) = 0;
  block_10:
  func_80273FB8();

}

