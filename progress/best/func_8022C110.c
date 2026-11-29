s32 func_80103480();
extern volatile int D_80059794;
void func_8022C110(void *arg0, s32 arg1_in, s32 arg2, char arg3)
{
  u32 __repair_temp_t1_arm;
  s32 arg1;
  s32 temp_a1;
  s32 var_a2;
  s32 var_a3;
  s32 var_t2;
  s32 var_t3;
  u32 temp_t1;
  u8 *temp_v1;
  s32 *__base_D_80059794;
  __base_D_80059794 = &D_80059794;
  arg1 &= 0xFF;
  arg1 = arg1_in;
  var_a3 = arg3;
  var_t2 = 0;
  temp_t1 = ((u8) (*((u8 *) (((char *) arg0) + 4)))) >> 1;
  if ((*((u8 *) (((char *) arg0) + 5))) != 0)
  {
__repair_temp_t1_arm = temp_t1;
    var_t3 = ((u32) arg1) >> 1; do { do { do { temp_a1 = var_t3 & 0xFF; } while (0); } while (0); } while (0);
    var_t3 = 0;
    loop_goto_1:
    {
      var_a2 = 0;
      if (__repair_temp_t1_arm != 0)
      {
        do { do { do { var_a3 = temp_a1; } while (0); } while (0); } while (0);
        do
        {
          if (var_a3 >= ((s32) __repair_temp_t1_arm))
          {
            var_a3 -= __repair_temp_t1_arm;
          }
          temp_v1 = ((*((s32 *) (((char *) arg0) + 0xC))) + var_t3) + var_a2;
          var_a2 += 1;
          *((s8 *) (((*(&D_80059794)) + var_t3) + var_a3)) = *temp_v1;
 do { var_a3 = var_a2 + temp_a1; } while (0);
        }
        while (var_a2 < ((s32) __repair_temp_t1_arm));
      }
      var_t3 += __repair_temp_t1_arm;
      var_t2 += 1;
    }
    if (var_t2 < ((s32) (*((u8 *) (((char *) arg0) + 5)))))
    {
        goto loop_goto_1;
    }
  }
  func_80103480(*((s32 *) (((char *) arg0) + 0xC)), *(&D_80059794), temp_t1 * (*((u8 *) (((char *) arg0) + 5))), var_a3);
}
