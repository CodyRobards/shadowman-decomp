s32 *func_80103878();
s32 func_80103B98();
s32 *func_801043F8();
s32 func_80104C50();
s32 func_80104DE0();
s32 func_80104EC4();
u16 func_8023648C();
s32 func_802364D0();
extern u16 D_8002D440;
inline static int inline_fn(u16 arg0)
{
  return arg0 * 6;
}

void func_8023CA64(void *arg0, s32 arg1)
{
  s32 *var_v0;
  s32 *var_a3;
  s32 temp_v0;
  s32 temp_a0;
  s32 *temp_v0_2;
  s32 var_a1;
  u32 var_s2;
  char *var_s0;
  char *var_s1;
  void *temp_a0_2;
  s32 *temp_v0_4;
  s32 temp_v0_3;
  if (arg1 & 0xFF)
  {
    var_v0 = func_80103878(0x1C, 2, 0);
  }
  else
  {
    var_v0 = func_801043F8(0x1C, 2, 0);
  }
  temp_v0 = func_80104C50(*((s32 *) (((u8 *) arg0) + 0x10)), *((s16 *) (((u8 *) arg0) + 0x14)));
  func_802364D0(temp_v0);
  *((u16 *) (((u8 *) var_v0) + 0)) = func_8023648C(temp_v0);
  *((u16 *) (((u8 *) var_v0) + 2)) = func_8023648C(temp_v0);
  *((u16 *) (((u8 *) var_v0) + 4)) = func_8023648C(temp_v0);
  D_8002D440 = func_8023648C(temp_v0);
  do
  {
    do
    {
      temp_a0 = ((*((u16 *) (((u8 *) var_v0) + 0))) * 0x10) + ((*((u16 *) (((u8 *) var_v0) + 2))) * 0x3C);
    }
    while (0);
  }
  while (0);
  if (arg1 & 0xFF)
  {
    var_a3 = func_80103878(temp_a0, 2, 0);
  }
  else
  {
    var_a3 = func_801043F8(temp_a0, 2, 0);
  }
  *((s32 **) (((u8 *) var_v0) + 0x18)) = var_a3;
  var_a3 += (*((u16 *) (((u8 *) var_v0) + 0))) * 4;
  *((s32 **) (((u8 *) var_v0) + 8)) = var_a3;
  var_a3 += (*((u16 *) (((u8 *) var_v0) + 0))) * 0xC;
  *((s32 **) (((u8 *) var_v0) + 0xC)) = var_a3;
  *((s32 **) (((u8 *) var_v0) + 0x10)) = func_80103878((*((u16 *) (((u8 *) var_v0) + 4))) * 2, 2, 0, var_a3);
  *((s32 **) (((u8 *) var_v0) + 0x14)) = func_80103878(inline_fn(D_8002D440), 2, 0);
  func_80104EC4((var_s2 = 0, *((s32 **) (((u8 *) var_v0) + 0x18))), 4, *((u16 *) (((u8 *) var_v0) + 0)), temp_v0);
  func_80104EC4(*((s32 **) (((u8 *) var_v0) + 8)), 0xC, *((u16 *) (((u8 *) var_v0) + 0)), temp_v0);
  var_s1 = *((char **) (((u8 *) var_v0) + 0xC));
  if ((*((u16 *) (((u8 *) var_v0) + 2))) != 0)
  {
    var_s0 = var_s1 + 0xC;
    loop_goto_1:
    {
      *((s32 *) var_s1) = func_802364D0(temp_v0);
      *((u16 *) (var_s0 - 8)) = func_8023648C(temp_v0);
      *((u16 *) (var_s0 - 6)) = func_8023648C(temp_v0);
      *((u16 *) (var_s0 - 4)) = func_8023648C(temp_v0);
      func_80104EC4(var_s0, 4, 0xC, temp_v0);
      do
      {
        var_s2 += 1;
      }
      while (0);
      do
      {
        var_s0 += 0x3C;
      }
      while (0);
      do
      {
        var_s1 += 0x3C;
      }
      while (0);
    }

    if (var_s2 < (*((u16 *) (((u8 *) var_v0) + 2))))
    {
      goto loop_goto_1;
    }
  }
  func_80104EC4(*((s32 **) (((u8 *) var_v0) + 0x10)), 2, *((u16 *) (((u8 *) var_v0) + 4)), temp_v0);
  temp_v0_2 = func_80103878(inline_fn(D_8002D440), 2, 0);
  func_80104EC4(temp_v0_2, 6, D_8002D440, temp_v0);
  do
  {
    var_s2 = 0;
  }
  while (0);
  if (D_8002D440 != 0)
  {
    do
    {
      var_a1 = 0;
    }
    while (0);
    do
    {
      temp_v0_3 = var_s2 * 2;
      do
      {
        var_s2 += 1;
      }
      while (0);
      temp_a0_2 = ((u8 *) (*((s32 **) (((u8 *) var_v0) + 0x14)))) + var_a1;
      do
      {
        var_a1 += 6;
      }
      while (0);
      temp_v0_4 = (s32 *) (((u8 *) temp_v0_2) + inline_fn(*((s32 *) (temp_v0_3 + (*((s32 *) (((u8 *) var_v0) + 0x10)))))));
      *((s32 *) temp_a0_2) = *((s32 *) temp_v0_4);
      *((s16 *) (((u8 *) temp_a0_2) + 4)) = *((s16 *) (((u8 *) temp_v0_4) + 4));
    }
    while (var_s2 < D_8002D440);
  }
  func_80103B98(temp_v0_2);
  func_80104DE0(temp_v0);
  *((s32 **) (((u8 *) arg0) + 8)) = var_v0;
}

