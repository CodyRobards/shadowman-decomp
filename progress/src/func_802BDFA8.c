extern unsigned char gSceneObjectId;
volatile long point_inside_box(f32, f32, f32, s32);
s32 set_active_model();
extern void *gCurrentLevel;
extern s32 gObjectList;
extern unsigned char gCamera[];
void func_802BDFA8(f32 arg0, f32 arg1, f32 arg2)
{
  char *var_s1;
  s16 temp_a1;
  s32 temp_s3;
  s32 var_s2;
  temp_s3 = *((s16 *) (((char *) gCurrentLevel) + 0x22));
  var_s1 = *((s16 **) (((char *) gCurrentLevel) + 0xC));
  var_s2 = 0;
  if (temp_s3 > 0)
  {
    do
    {
      if (((*((s16 *) var_s1)) == 0) && (point_inside_box(arg0, arg1, arg2, var_s1 + 4) != 0))
      {
        temp_a1 = *((s16 *) (var_s1 + 2));
        if ((*((s32 *) (((char *) gCurrentLevel) + 0))) != temp_a1)
        {
          set_active_model(gObjectList, temp_a1, 1);
          gCamera[0x71] = *((u8 *) (var_s1 + 3));
        }
      }
      var_s1 += 0x1C;
      var_s2 += 1;
    }
    while (var_s2 < temp_s3);
  }
}

