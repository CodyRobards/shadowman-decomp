void *func_801043F8();
s32 func_8022F60C();
extern s16 D_2021A0;
extern s16 D_2021F4;
extern u32 D_80000318;
extern char D_8003A4F4[];
extern char D_8004AE48[];
extern void *D_80059870;
extern void *D_80059874;
extern void *D_80059878;
extern u16 D_80059880;
void func_8022F430(void)
{
  char *__base_D_8003A4F4;
  s16 *var_a0_2;
  char *var_t0;
  s32 temp_a2;
  s32 var_v1_2;
  short var_a3;
  u16 var_v0;
  u32 var_a0;
  
u32 __repair_phase_var_a0_3;
u32 __repair_phase___repair_phase_var_a0_3;
  
  u32 var_a0_4_b1;
  void *var_a1;
void *__repair_phase_var_a1;
  void *var_v1;
  void *var_v1_3;
  s32 *temp;
  func_8022F60C();
  if (((u32) D_80000318) > 0x400000U)
  {
    D_80059880 = 0x600;
  }
  else
  {
    D_80059880 = 0x300;
  }
  D_80059874 = func_801043F8(D_80059880 * 8, 3, 0);
  D_80059878 = func_801043F8(D_80059880 << 8, 3, 0);
  var_a1 = D_80059878;
  D_80059870 = func_801043F8(0xED80, 3, 0);
  var_a0 = 0;
  if (D_80059880 != 0)
  {
    var_v1 = D_80059874;
    __repair_rows:
    {
      *((void **) (((char *) var_v1) + 4)) = var_a1;
      var_a1 += 0x100;
      *((s16 *) (((char *) var_v1) + 0)) = 0xFFFF;
      *((s16 *) (((char *) var_v1) + 2)) = 0;
      var_v1 += 8;
      var_a0 += 1;
    }

    if (var_a0 < ((u16) D_80059880))
    {
      goto __repair_rows;
    }
  }
  if (((u32) D_80000318) > 0x400000U)
  {
    var_a0_2 = &D_2021A0;
  }
  else
  {
    var_a0_2 = &D_2021F4;
  }
  if ((*var_a0_2) != (-1))
  {
    { s16 *__fence_var_a0_2; do { do { __fence_var_a0_2 = var_a0_2; } while (0); } while (0); var_t0 = __fence_var_a0_2; }
    do { do { var_v1_2 = *((s16 *) var_t0); } while (0); } while (0);
    do
    {
      do { var_t0 += 2;
      var_a3 = 0;
      __repair_phase___repair_phase_var_a0_3 = 0;
      __base_D_8003A4F4 = D_8003A4F4;
      __repair_phase_var_a1 = D_80059870; } while (0);
      temp = (s32 *) (((char *) __repair_phase_var_a1) + 0);
      temp_a2 = *((s16 *) (((char *) ((var_v1_2 * 0x38) + __base_D_8003A4F4)) + 0x2C));
      loop_12:
      if ((*temp) != D_8004AE48)
      {
        __repair_phase___repair_phase_var_a0_3 += 1;
        goto block_19;
      }

      var_a3 = 1;
      if ((*((s16 *) (((char *) __repair_phase_var_a1) + 4))) != temp_a2)
      {
        __repair_phase___repair_phase_var_a0_3 += 1;
        block_19:
        __repair_phase_var_a1 += 0x20;

        if (__repair_phase___repair_phase_var_a0_3 < 0x76CU)
        {
          goto loop_12;
        }
      }
      var_v1_3 = D_80059870;
      /*__repair_loop_weight*/do { var_a0_4_b1 = 0; } while (0); if (var_a3 == 0)
      {
        loop_22:
        if ((*((s32 **) (((char *) var_v1_3) + 0))) != NULL)
        {
          var_a0_4_b1 += 1;
          goto block_29;
        }

        if ((*((s16 *) (((char *) var_v1_3) + 4))) == 0)
        {
          *((s32 **) (((char *) var_v1_3) + 0)) = D_8004AE48;
          *((s16 *) (((char *) var_v1_3) + 4)) = temp_a2;
          *((s16 *) (((char *) var_v1_3) + 6)) = 4;
        }
        else
        {
          var_a0_4_b1 += 1;
          block_29:
          var_v1_3 += 0x20;

          if (var_a0_4_b1 < 0x76CU)
          {
            goto loop_22;
          }
        }
      }
      do { do { var_v1_2 = *((s16 *) var_t0); } while (0); } while (0);
    }
    while (var_v1_2 != (-1));
  }
}

