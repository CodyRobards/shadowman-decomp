extern short D_80044EC6;
extern int D_80044EB0;
extern int D_80030E54;
extern unsigned char D_8007DB7F;
s32 func_80267F78(f32, s32, s32 *);
s32 func_802A52E4();
extern char D_80030E40[];
extern u8 D_8004DF50[];
extern char D_8007558C[];
extern char D_8007DB78[];
inline static char *inline_fn(char *arg0)
{
  return (char *) arg0;
}

inline static int inline_fn2(char *arg0)
{
  return (*((s32 *) (inline_fn(arg0) + 0x1C))) != (-1);
}

void func_802BE2D0(void)
{
  int *__base_D_80044EB0;
  char *var_a0;
  s32 var_a1;
  void *temp_v0;
  void *temp_v1;
  var_a1 = 0;
  __base_D_80044EB0 = &D_80044EB0;
  var_a0 = __base_D_80044EB0;
  loop_1:
  if (D_80044EC6 == 0)
  {
    var_a1 += 1;
    goto block_22;
  }

  if ((*__base_D_80044EB0) == 0)
  {
    var_a1 += 1;
    goto block_22;
  }
  if (inline_fn2(var_a0) && ((temp_v1 = *((s32 **) (inline_fn(var_a0) + 0x24)), temp_v1 != NULL)))
  {
    temp_v0 = *((s32 **) (inline_fn(var_a0) + 0x20));
    if (temp_v0 == NULL)
    {
      var_a1 += 1;
      goto block_22;
    }
    if ((*((s32 *) (((char *) temp_v0) + 0x88))) != 0)
    {
      var_a1 += 1;
      goto block_22;
    }
    if ((*((*((u8 *) (inline_fn(temp_v1) + 2))) + D_8004DF50)) == 0xA)
    {
      if (D_80030E54 & 2)
      {
        func_802A52E4(2, 0x10, __base_D_80044EB0);
        func_802A52E4(2, 0x14);
        return;
      }
      if (D_8007DB7F == 0)
      {
        func_80267F78(*((f32 *) 0x218174), 2, D_8007558C);
      }
    }
    else
    {
      var_a1 += 1;
      block_22:
      var_a0 += 0xC;

      if (var_a1 >= 5)
      {
      }
      else
      {
        goto loop_1;
      }
    }
  }
}

