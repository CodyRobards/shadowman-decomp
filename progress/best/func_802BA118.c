extern u8 D_80036E30[];
s32 func_802BA118(s32 arg0, u32 arg1)
{
s32 __repair_phase_var_v0_2_b1;
  s32 var_v0_2_b1;

  s32 *__base_D_80036E30;
  char *var_v1;
  s32 var_a2;
  s32 __repair_phase_var_v0;
  s32 var_v0_2;
  s32 key;
  s32 key_copy;
  u8 *temp;
  { if (arg1 >= 4U)
  {
    return -1;
  } }
  __base_D_80036E30 = D_80036E30;
  var_a2 = -1;
  if ((*D_80036E30) != (-1))
  {
    var_v0_2_b1 = *var_v1;
    do { var_v1 = __base_D_80036E30;
    var_a2 = 0; } while (0);
    key_copy = __repair_phase_var_v0_2_b1;
    __repair_phase_var_v0_2_b1 = var_v0_2_b1;
    for (;;) {
        var_v1 += 0x18;

        { if (key_copy != arg0) { __repair_phase_var_v0_2_b1 = *((s32 *) var_v1); var_a2 += 0x18; if (((s32) __repair_phase_var_v0_2_b1) == (-1)) { return -1; } continue; } __repair_phase_var_v0 = ((arg1 * 4) + var_a2); temp = __repair_phase_var_v0 + D_80036E30; __repair_phase_var_v0 = *((s32 *) (((char *) temp) + 8)); }
        break;
    }
    return __repair_phase_var_v0;
  }
  return var_a2;
}
