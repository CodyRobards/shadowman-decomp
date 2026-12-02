extern float D_8002D200[];
extern float D_8002D204;
s32 func_80103B98();
s32 func_8021FB8C();
s32 func_8022953C();
s32 func_80236450();
extern char D_2D70B0[];
extern s32 D_8000030C;
extern u32 D_80000318;
extern s8 D_80046390;
extern u8 D_80046391;
extern u16 D_80046392;
extern volatile s32 D_80046394;
extern char D_8004AE08[];
extern s32 D_800590C0;
struct __rows_D_2D70B0_8
{
  struct 
  {
    s32 m0;
    char p4[0x4];
  } e[1];
};
void func_802DAF40(void *arg0)
{
  float held_D_8002D200;
  f32 temp_fv0;
  f32 temp_fv0f;
  f32 temp_fv0f_2;
  f32 temp_fv0f_3;
  f32 var_fv0;
  f32 var_fv0_2;
  s16 temp_a2;
  s32 temp_a0;
  u8 var_a2;
  u16 temp_v0;
  u8 temp_v0_2;
  void *temp_v1;
  do
  {
    held_D_8002D200 = D_8002D200[0];
  }
  while (0);
  if (!((*((u16 *) (((char *) arg0) + 0x36))) & 0x80))
  {
    if (D_80046394 == 0)
    {
      D_80046394 = func_80236450(D_8004AE08, ((struct __rows_D_2D70B0_8 *) D_2D70B0)->e[D_80046391].m0);
      D_80046392 = 0;
    }
    temp_v0 = D_80046392 + 1;
    D_80046392 = temp_v0;
    if (((u32) (temp_v0 & 0xFFFF)) < 0x1EU)
    {
      var_fv0 = ((f32) D_80046392) * (*((f32 *) 0x2D70E4));
      temp_fv0f = *((f32 *) 0x2D70E8);
      if (temp_fv0f <= var_fv0)
      {
        var_fv0_2 = var_fv0 - temp_fv0f;
        goto block_11;
      }
      goto block_10;
    }
    temp_fv0f_2 = *((f32 *) 0x2D70EC);
    temp_fv0 = (f32) D_80046392;
    if (temp_fv0f_2 < temp_fv0)
    {
      var_fv0 = (*((f32 *) 0x2D70F4)) - ((temp_fv0 - temp_fv0f_2) * (*((f32 *) 0x2D70F0)));
      temp_fv0f_3 = *((f32 *) 0x2D70F8);
      if (temp_fv0f_3 > var_fv0)
      {
        block_10:
        var_a2 = (s32) var_fv0;

      }
      else
      {
        var_fv0_2 = var_fv0 - temp_fv0f_3;
        block_11:
        var_a2 = ((s32) var_fv0_2) | 0x80000000;

      }
    }
    else
    {
      if ((D_8000030C == 1) && (D_800590C0 & 0x9000))
      {
        D_80046392 = 0xD1;
      }
      var_a2 = 0xFF;
    }
    {
      u8 *bp = D_2D70B0;
      temp_v1 = bp + (D_80046391 * 8);
    }
    temp_a2 = *((s16 *) (((char *) temp_v1) + 2));
    func_8021FB8C(*((u8 *) (((char *) temp_v1) + 5)), *((u8 *) (((char *) temp_v1) + 6)), (s16) ((s32) (((f32) temp_a2) * held_D_8002D200)), (s16) ((s32) (((f32) (*((u8 *) (((char *) temp_v1) + 4)))) * D_8002D204)), (s32) temp_a2, (s32) (*((u8 *) (((char *) temp_v1) + 4))), D_80046394, 0, 0, 2, 0xFF, 0xFF, 0xFF, var_a2 & 0xFF);
    if ((*((f32 *) 0x2D70FC)) <= ((f32) D_80046392))
    {
      func_80103B98(D_80046394);
      D_80046394 = 0;
      temp_v0_2 = D_80046391 + 1;
      do
      {
        D_80046391 = temp_v0_2;
      }
      while (0);
      temp_a0 = temp_v0_2 & 0xFF;
      if ((*((s32 *) ((temp_a0 * 8) + D_2D70B0))) == (-1))
      {
        D_80046390 = 0;
        do
        {
          func_8022953C(arg0);
        }
        while (0);
        return;
      }
      if ((temp_a0 == 1) && (((u32) D_80000318) <= 0x400000U))
      {
 do { D_80046391 = temp_a0 + 1; } while (0);
      }
    }
  }
}
