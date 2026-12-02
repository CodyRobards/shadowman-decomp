extern int D_80050438;
extern volatile int D_8005043C;
void *func_80116190();
s32 func_80116410();
s32 func_80116D80();
s32 func_80116EB0();
s32 func_801173B0();
s32 osGetCount();
extern u16 D_8004F0E0;
extern s32 D_80050430;
extern s32 D_80050434;
inline static char *inline_fn(void *arg0, int arg1)
{
  return ((char *) arg0) + arg1;
}

void func_80116010(void *arg0)
{
  void *__repair_entry_temp_v0_3;
    int *__base_D_80050438;
    u16 *__base_D_8004F0E0;
  u16 *sp10;
  s32 temp_a0;
  s32 temp_v0_4;
  s32 temp_v1_2;
  u16 temp_v0;
  u16 temp_v0_2;
  u16 temp_v1;
  u32 temp_s0_2;
  u32 temp_v1_3;
  void *temp_v0_3;
  s32 timer_enabled;
  timer_enabled = 0;
  do { do { do { sp10 = NULL; } while (0); } while (0); } while (0); temp_v0 = *((u16 *) inline_fn(func_80116190(), 2)); do { do { do { __base_D_8004F0E0 = &D_8004F0E0; } while (0); } while (0); } while (0);
 (*__base_D_8004F0E0) = temp_v0;
  if (!(temp_v0 & 0xFFFF))
  {
    (*__base_D_8004F0E0) = 1;
  }
  for (;;)
  {
    do
    {
      do { do { do { do { do { do { do { func_80116D80(*((s32 *) inline_fn(arg0, 0xC)), &sp10, 1); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0);
    }
    while (0);
    temp_v1 = *sp10;
    if (temp_v1 == 0xD)
    {
      func_80116410();
      temp_v0_2 = (*__base_D_8004F0E0) - 1; (*__base_D_8004F0E0) = temp_v0_2;
      if (!(temp_v0_2 & 0xFFFF))
      {
        __repair_entry_temp_v0_3 = temp_v0_3;
        temp_v0_3 = func_80116190(); do { temp_a0 = *((s32 *) inline_fn(__repair_entry_temp_v0_3, 0x10)); } while (0);
        if (temp_a0)
        {
          do { func_80116EB0(temp_a0, *((s32 *) inline_fn(temp_v0_3, 0x14)), 0); } while (0);
        }
        (*__base_D_8004F0E0) = *((u16 *) (((char *) temp_v0_3) + 2));
      }
      D_80050434 += 1;
      if (timer_enabled)
      {
        temp_v1_2 = osGetCount(); do { do { do { do { __base_D_80050438 = &D_80050438; } while (0); } while (0); } while (0); } while (0);
 (*__base_D_80050438) = 0; D_8005043C = temp_v1_2;
      }
      temp_v0_4 = osGetCount(); do { temp_a0 = D_80050430; } while (0);
      D_80050430 = temp_v0_4; temp_s0_2 = temp_v0_4 - temp_a0; temp_v1_3 = D_8005043C + temp_s0_2; (*__base_D_80050438) += temp_v1_3 < temp_s0_2; D_8005043C = temp_v1_3;
      continue;
    }
    if (temp_v1 != 0xE)
    {
      continue;
    }
    func_801173B0();
    continue;
    break;
  }

}

