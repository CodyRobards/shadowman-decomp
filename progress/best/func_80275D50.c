s32 func_8026F6BC(s32);
extern char D_209890[];
extern char D_212078[];
extern u8 D_80052777;
extern s32 D_80074BB0;
extern void *D_8007AFF8;
typedef struct 
{
  u8 pad_0[0x48];
  s32 f48;
  u8 pad_4C[0xB];
  s8 f57;
  u8 f58;
} PtrRec_temp_a0;
inline static int inline_fn(s32 arg0)
{
  return arg0 & 0xFFFDFFFF;
}

void func_80275D50(u8 arg0, s32 arg1)
{
  char *__base_D_209890;
  s32 temp_s1 = arg1;
  
  s32 temp_v1_3;
  s32 var_a0;
  s32 var_a0_3;
  s32 var_a0_4;
  s32 var_a1 = arg1;
  void **var_a1_2;
  void *temp_a0;
  void *temp_a0_2;
  void *temp_v1;
  
  __base_D_209890 = D_209890;
  if ((*((s16 *) (((char *) (((D_80074BB0 * 0x34) + __base_D_209890) - 8)) + 8))) == 1)
  {
    if ((*((s16 *) (((char *) D_8007AFF8) + 0x5A))) < (*((s16 *) (((char *) ((((*((u8 *) (((char *) D_8007AFF8) + 0x40))) * 0x6C) + D_212078) - 6)) + 6))))
    {
      s32 var_v0_a1;
      var_a0 = arg0; var_v0_a1 = (*((s32 *) (((char *) D_8007AFF8) + 0x48))) | 0x28000;
      *((s32 *) (((char *) D_8007AFF8) + 0x48)) = var_v0_a1;
      func_8026F6BC(var_a0);
    }
    else
    {
      s32 var_v0_a2;
      var_a1 = 0xFFFF7FFF; var_v0_a2 = inline_fn((*((s32 *) (((char *) D_8007AFF8) + 0x48))) & 0xFFFF7FFF); var_a0 = temp_s1 & 0xFF;
      *((s32 *) (((char *) D_8007AFF8) + 0x48)) = var_v0_a2;
      func_8026F6BC(var_a0);
    }
    var_a1_2 = (void **) 0x80080000;
    goto block_7;
  }
  var_a1_2 = &D_8007AFF8; temp_a0_2 = D_8007AFF8;
  if ((*((s32 *) (((char *) temp_a0_2) + 0x48))) & 0x10000)
  {
    *((s8 *) (((char *) D_8007AFF8) + 0x57)) = 1;
    *((s8 *) (((char *) temp_a0_2) + 0x58)) = 7; var_a1_2 = &D_8007AFF8;
    block_7:
    temp_a0_2 = *var_a1_2;

  }
  if (((*((s8 *) (((char *) temp_a0_2) + 0x57))) != 0) && ((*((s8 *) (((char *) temp_a0_2) + 0x57)) = (s8) (((u8) (*((s8 *) (((char *) temp_a0_2) + 0x57)))) - D_80052777), temp_v1 = *var_a1_2, (*((s8 *) (((char *) temp_v1) + 0x57))) <= 0)))
  {
    *((u8 *) (((char *) temp_v1) + 0x58)) -= 1; temp_a0 = *var_a1_2;
    if (((s8) ((PtrRec_temp_a0 *) temp_a0)->f58) == 0)
    {
      temp_v1_3 = ((PtrRec_temp_a0 *) temp_a0)->f48;
      if (temp_v1_3 & 0x8000)
      {
        ((PtrRec_temp_a0 *) temp_a0)->f48 = temp_v1_3 | 0x20000; var_a0_4 = arg0;
      }
      else
      {
        ((PtrRec_temp_a0 *) temp_a0)->f48 = inline_fn(temp_v1_3); var_a0_4 = temp_s1 & 0xFF;
      }
      func_8026F6BC(var_a0_4);
      *((s8 *) (((char *) D_8007AFF8) + 0x58)) = 0;
      *((s8 *) (((char *) D_8007AFF8) + 0x57)) = 0;
    }
    else
    {
      ((PtrRec_temp_a0 *) temp_a0)->f57 = (s8) ((PtrRec_temp_a0 *) temp_a0)->f58; temp_a0_2 = *var_a1_2; var_a0_3 = *((s32 *) (((char *) temp_a0_2) + 0x48)); arg1=var_a0_3;
      if (arg1 & 0x20000)
      {
        *((s32 *) (((char *) temp_a0_2) + 0x48)) = inline_fn(arg1); var_a0_3 = temp_s1 & 0xFF;
        func_8026F6BC(var_a0_3);
      }
      else
      {
        *((s32 *) (((char *) temp_a0_2) + 0x48)) = arg1 | 0x20000; var_a0_3 = arg0;
        func_8026F6BC(var_a0_3);
      }
    }
  }
}

