s32 func_80105510();
void func_80105530(void *, s32, void *);
s32 func_8010580C(s32, void *);
s32 func_801058BC(void *, void *, ...);
void func_80105350(s32 arg0, s32 arg1, void *arg2)
{
  s32 temp_a0;
  u16 temp_a1;
  s32 temp_v0;
  s32 temp_v0_3;
  s32 var_a1;
  s32 var_a2;
  volatile unsigned int var_a2_2;
  s32 var_s2;
  u32 temp_v1;
  u32 temp_v1_4;
  char *var_s0;
  u8 temp_v0_4;
  u8 temp_v1_3;
  u8 *temp_v0_2;
  void *temp_v1_2;
  s32 temp;
  func_80105510();
  func_8010580C(2, arg2);
  if (((u32) (*((u32 *) (((char *) arg2) + 8)))) < ((u32) (*((u32 *) (((char *) arg2) + 0xC)))))
  {
    do
    {
      func_80105530(((u8 *) arg2) + 0x14, 0x10, arg2);
      func_80105530(((u8 *) arg2) + 0x114, 0x10, arg2);
      func_80105530(((u8 *) arg2) + 0x214, 0x10, arg2);
      var_s2 = func_8010580C(0x10, arg2);
      loop_4:
      temp_v0 = func_801058BC(((u8 *) arg2) + 0x14, arg2) - 1;

      temp = temp_v0 & 0xFFFF;
      var_a2 = temp_v0;
      var_a1 = var_s2 - 1;
      if (temp != 0xFFFF)
      {
        do
        {
          temp_a1 = var_a2 - 1;
          var_a2 = temp_a1;
          temp_v0_2 = *((void **) (((char *) arg2) + 4));
          temp_v1 = *((u32 *) (((char *) arg2) + 8));
          *((u8 *) temp_v1) = *((u8 *) (((char *) temp_v0_2) + 0));
          *((void **) (((char *) arg2) + 4)) = (void *) (temp_v0_2 + 1);
          *((u32 *) (((char *) arg2) + 8)) = (u32) (temp_v1 + 1);
        }
        while ((temp_a1 & 0xFFFF) != 0xFFFF);
        var_a1 = var_s2 - 1;
        var_s2 = var_a1;
      }
      else
      {
        var_s2 = var_a1;
      }
      temp_v1_2 = *((void **) (((char *) arg2) + 4));
      temp_v1_3 = *((u8 *) (((char *) arg2) + 0));
      *((s32 *) (((char *) arg2) + 0x10)) = (s32) ((((((*((u8 *) (((char *) temp_v1_2) + 2))) << 0x10) + ((*((u8 *) (((char *) temp_v1_2) + 1))) << 8)) + (*((u8 *) (((char *) temp_v1_2) + 0)))) << temp_v1_3) + ((*((s32 *) (((char *) arg2) + 0x10))) & ((1 << temp_v1_3) - 1)));
      if (var_a1 != 0)
      {
        var_s0 = ((char *) (*((u32 *) (((char *) arg2) + 8)))) - ((func_801058BC(((u8 *) arg2) + 0x114, arg2, var_a2) & 0xFFFF) + 1);
        temp_v0_3 = func_801058BC(((u8 *) arg2) + 0x214, arg2) + 1;
        var_a2_2 = temp_v0_3;
        if ((temp_v0_3 & 0xFFFF) != 0xFFFF)
        {
          do
          {
            temp_v0_4 = *((u8 *) var_s0);
            var_s0 += 1;
            temp_a0 = var_a2_2 - 1;
            var_a2_2 = temp_a0;
            temp_v1_4 = *((u32 *) (((char *) arg2) + 8));
            *((u8 *) temp_v1_4) = temp_v0_4;
            *((u32 *) (((char *) arg2) + 8)) = (u32) (temp_v1_4 + 1);
          }
          while ((temp_a0 & 0xFFFF) != 0xFFFF);
        }
        goto loop_4;
      }
    }
    while (((u32) (*((u32 *) (((char *) arg2) + 8)))) < ((u32) (*((u32 *) (((char *) arg2) + 0xC)))));
  }
}

