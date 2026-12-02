s32 func_8010A020();
s32 func_80113AD0();
s16 func_8023646C();
s16 func_8023648C();
extern char D_202970[];
typedef struct 
{
  s32 w[8];
} Words8;
extern Words8 D_00211DE4;
void func_8026DC98(s32 arg0, s32 arg1, s16 *arg2)
{
  s32 __index_D_202970;
  char *__base_D_202970;
  s32 sp[8];
  char *var_s5;
  s16 temp_a1;
  unsigned long temp_s0;
  s16 temp_s0_2;
  s16 temp_v0;
  s16 temp_v0_2;
  s16 var_s3;
  s16 var_s6;
  s32 temp_v0_3;
  s32 temp_v1;
  void *var_s2;
  void *var_s2_entry;
  var_s5 = (char *) arg2;
  *((Words8 *) sp) = D_00211DE4;
  temp_a1 = arg1 - 1;
  var_s6 = temp_a1;
  do
  {
    if (temp_a1 != (-1))
    {
      var_s2_entry = arg2 + 4;
      do
      {
        *((s16 *) var_s5) = func_8023648C(arg0);
        *((s32 *) var_s2) = 0;
        func_8023646C(arg0);
        *((s16 *) (((u8 *) var_s2) + 4)) = 0;
        do
        {
          temp_s0 = func_8023646C(arg0);
        }
        while (0);
        temp_v1 = func_80113AD0() % temp_s0;
        *((s16 *) (((u8 *) var_s2) - 2)) = -1;
        {
          do
          {
            temp_s0_2 = temp_s0 - 1;
            var_s3 = temp_s0_2;
            if (temp_s0_2 != (-1))
            {
              s32 var_s1;
              do
              {
                var_s1 = temp_v1;
              }
              while (0);
              do
              {
                if ((var_s1 << 0x10) == 0)
                {
                  *((s16 *) (((u8 *) var_s2) - 2)) = func_8023648C(arg0);
                }
                else
                {
                  func_8023648C(arg0);
                }
                temp_v0_2 = var_s3 - 1;
                var_s3 = temp_v0_2;
                var_s1 -= 1;
              }
              while (temp_v0_2 != (-1));
            }
            func_8010A020(*((s16 *) (((u8 *) var_s2) - 2)), *((s32 *) (((u8 *) sp) + ((func_8023646C(arg0) & 0xFF) * 4))));
            temp_v0_3 = func_8023646C(arg0) & 0xFF;
            if (temp_v0_3 != 0)
            {
              __index_D_202970 = (temp_v0_3 - 1) * 4;
              __base_D_202970 = D_202970;
              *((s32 *) var_s2) = *((s32 *) (__base_D_202970 + __index_D_202970));
            }
            var_s2 = ((u8 *) var_s2) + 0xC;
            temp_v0 = var_s6 - ((unsigned char) 1);
            var_s6 = temp_v0;
          }
          while (0);
        }
        var_s5 += 0xC;
      }
      while (temp_v0 != (-1));
    }
  }
  while (0);
}

