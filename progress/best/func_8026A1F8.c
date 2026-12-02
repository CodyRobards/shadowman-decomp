s32 func_80268FE4(s32 *, s32);
s32 func_802690B4(s32 *, s32);
extern s32 D_80075AA8;
extern s32 D_80075AC0;
inline static char *inline_fn(s32 *arg0)
{
  return ((char *) arg0) + 0x40;
}

s32 func_8026A1F8(s32 *arg0, s32 arg1)
{
  s32 *hoist_D_80075AA8;
  s32 *var_a0;
  s32 var_a1;
  s32 temp_v0;
  volatile int pad;
  s32 temp_v0_2;
  var_a0 = arg0;
  var_a1 = arg1;
  if (var_a0 == NULL)
  {
    hoist_D_80075AA8 = &D_80075AA8;
    if (((((*((s32 *) inline_fn(hoist_D_80075AA8))) != 0) || ((*((s32 *) (((char *) hoist_D_80075AA8) + 0x44))) != 0)) || ((*((s32 *) (((char *) hoist_D_80075AA8) + 0x48))) != 0)) || (!((*((s32 *) (((char *) hoist_D_80075AA8) + 0x14))) & 1)))
    {
      var_a0 = &D_80075AA8;
      var_a1 = 1;
      *((s32 *) (((char *) hoist_D_80075AA8) + 0x40)) = 0;
      *((s32 *) (((char *) hoist_D_80075AA8) + 0x44)) = 0;
      *((s32 *) (((char *) hoist_D_80075AA8) + 0x48)) = 0;
      *((s32 *) (((char *) hoist_D_80075AA8) + 0x18)) = 1;
      *((s32 *) (((char *) hoist_D_80075AA8) + 0x1C)) = 0xB4;
      if ((*((s32 *) (((char *) hoist_D_80075AA8) + 0x14))) & 1)
      {
        goto block_7;
      }
      *((s32 *) (((char *) hoist_D_80075AA8) + 0x18)) = 1;
    }
    else
    {
      block_7:
      temp_v0 = (*((s32 *) (((char *) hoist_D_80075AA8) + 0x1C))) - 1;

      *((s32 *) (((char *) hoist_D_80075AA8) + 0x1C)) = temp_v0;
      if (temp_v0 < 0)
      {
        *((s32 *) (((char *) hoist_D_80075AA8) + 0x18)) = 0;
      }
    }
    if (D_80075AC0 == 1)
    {
      func_80268FE4(var_a0, var_a1);
    }
  }
  else
  {
    if (((((((*((s32 *) (((char *) hoist_D_80075AA8) + 0x40))) != 0) || ((*((s32 *) (((char *) hoist_D_80075AA8) + 0x44))) != 0)) || ((*((s32 *) (((char *) hoist_D_80075AA8) + 0x4C))) != 0)) || ((*((s32 *) (((char *) hoist_D_80075AA8) + 0x50))) != 0)) || ((*((s32 *) (((char *) hoist_D_80075AA8) + 0x54))) != 0)) || (!((*((s32 *) (((char *) hoist_D_80075AA8) + 0x14))) & 1)))
    {
      var_a0 = &D_80075AA8;
      var_a1 = 1;
      *((s32 *) (((char *) hoist_D_80075AA8) + 0x40)) = 0;
      *((s32 *) (((char *) hoist_D_80075AA8) + 0x44)) = 0;
      *((s32 *) (((char *) hoist_D_80075AA8) + 0x4C)) = 0;
      *((s32 *) (((char *) hoist_D_80075AA8) + 0x50)) = 0;
      *((s32 *) (((char *) hoist_D_80075AA8) + 0x54)) = 0;
      *((s32 *) (((char *) hoist_D_80075AA8) + 0x18)) = 1;
      *((s32 *) (((char *) hoist_D_80075AA8) + 0x1C)) = 0xB4;
      if ((*((s32 *) (((char *) hoist_D_80075AA8) + 0x14))) & 1)
      {
        goto block_20;
      }
      *((s32 *) (((char *) hoist_D_80075AA8) + 0x18)) = 1;
    }
    else
    {
      block_20:
      temp_v0_2 = (*((s32 *) (((char *) hoist_D_80075AA8) + 0x1C))) - 1;

      *((s32 *) (((char *) hoist_D_80075AA8) + 0x1C)) = temp_v0_2;
      if (temp_v0_2 < 0)
      {
        *((s32 *) (((char *) hoist_D_80075AA8) + 0x18)) = 0;
      }
    }
    if (D_80075AC0 == 1)
    {
      func_802690B4(var_a0, var_a1);
    }
  }
  return 1;
}

