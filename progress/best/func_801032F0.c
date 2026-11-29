s32 func_801186D0();
s32 func_8011BF20();
extern char D_100530[];
extern char D_100534[];
extern s32 D_8001E410;
extern char D_8004A440[];
u8 *func_801032F0(f32 arg0, s16 arg1)
{
  s32 *__base_D_8001E410;
  char *__base_D_8004A440;
  char sp10[0x20];
  f32 temp_fv0;
  f32 var_fv1;
  s32 temp_a0;
  s32 key;
  s32 key_copy;
  s32 var_v1;
  s32 var_v1_2;
  u8 *temp_s2;
  __base_D_8001E410 = &D_8001E410;
  __base_D_8004A440 = D_8004A440;
  temp_a0 = (*(&D_8001E410)) * 0x14;
  temp_s2 = temp_a0 + __base_D_8004A440;
  temp_a0 = (*__base_D_8001E410) + 1;
  *__base_D_8001E410 = temp_a0;
  if (temp_a0 >= 0xA)
  {
    *__base_D_8001E410 = 0;
  }
  func_801186D0(temp_s2, D_100530, (s32) arg0);
  if (arg1 != 0)
  {
    temp_a0 = arg1 - 1;
    var_fv1 = *((f32 *) 0x100538);
    if (temp_a0 > 0)
    {
      temp_fv0 = var_fv1;
      var_v1 = 1;
 do { key_copy = key; key = temp_a0; } while (0);
      do
      {
        var_fv1 *= temp_fv0;
        var_v1 += 1;
      }
      while (var_v1 < key_copy);
    }
    func_801186D0(sp10, D_100534, (s32) ((arg0 * var_fv1) - (((f32) ((s32) arg0)) * var_fv1)));
    func_8011BF20(temp_s2, sp10);
    __base_D_8004A440 = temp_s2 + 1;
    if ((*temp_s2) != 0x2E)
    {
      do
      {
        __base_D_8004A440 += 1;
      }
      while ((*((u8 *) __base_D_8004A440)) != 0x2E);
    }
    var_v1_2 = 0;
    if ((*((u8 *) __base_D_8004A440)) != 0)
    {
      do
      {
        __base_D_8004A440 += 1;
        var_v1_2 += 1;
      }
      while ((*((u8 *) __base_D_8004A440)) != 0);
    }
    if (var_v1_2 < arg1)
    {
      do
      {
        *((u8 *) __base_D_8004A440) = 0x30;
        var_v1_2 += 1;
        __base_D_8004A440 += 1;
      }
      while (var_v1_2 < arg1);
    }
    *((u8 *) __base_D_8004A440) = 0;
  }
  return temp_s2;
}
