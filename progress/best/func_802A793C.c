extern float D_8007BD50;
extern float D_8007BD54;
extern float D_8007BD58;
extern u32 D_80036E08;
extern char D_8007BBD0[];
extern s32 D_8007BD3C;
extern void *D_8007BD6C;
typedef struct 
{
  f32 __repair_v[3];
} __repair_vec3;
volatile unsigned int func_802A793C(s32 arg0, void *arg1)
{
  u32 *__base_D_80036E08;
  f32 temp_fv0;
  f32 temp_fv0f;
  f32 temp_fv1;
  f32 temp_fv1f;
  void *temp_v0;
  void *temp_v0_2;
  if ((*((f32 *) (((char *) D_8007BD6C) + 0x30))) != 0.0f)
  {
    temp_fv0f = (*((f32 *) (((char *) arg1) + 0x24))) - (*((f32 *) (((char *) D_8007BD6C) + 0x54)));
    temp_fv1f = (*((f32 *) (((char *) arg1) + 0x28))) - (*((f32 *) (((char *) D_8007BD6C) + 0x58)));
    temp_fv1 = (*((f32 *) (((char *) arg1) + 0x2C))) - (*((f32 *) (((char *) D_8007BD6C) + 0x5C)));
    temp_fv0 = *((f32 *) (((char *) D_8007BD6C) + 0x24));
    if ((((temp_fv0f * temp_fv0f) + (temp_fv1f * temp_fv1f)) + (temp_fv1 * temp_fv1)) < (temp_fv0 * temp_fv0))
    {
      D_8007BD50 = (f32) (*((f32 *) (((char *) D_8007BD6C) + 0x54)));
      D_8007BD54 = (f32) (*((f32 *) (((char *) D_8007BD6C) + 0x58)));
      D_8007BD58 = (f32) (*((f32 *) (((char *) D_8007BD6C) + 0x5C)));
      D_8007BD3C = 0;
      __base_D_80036E08 = &D_80036E08;
      if (((u32) (*__base_D_80036E08)) < 0xAU)
      {
 do { *(((*__base_D_80036E08) * 0x24) + D_8007BBD0) = 2; temp_v0 = (void *) ((*__base_D_80036E08) * 0x24); temp_v0 = (void *) (((char *) temp_v0) + ((s32) D_8007BBD0)); *((__repair_vec3 *) (((s8 *) temp_v0) + 0xC)) = *((__repair_vec3 *) (((s8 *) D_8007BD6C) + 0x54)); } while (0);
        temp_v0_2 = ((*__base_D_80036E08) * 0x24) + D_8007BBD0;
        *((s32 *) (((char *) temp_v0_2) + 0x1C)) = 0;
        *((s32 *) (((char *) temp_v0_2) + 0x18)) = arg0;
        *__base_D_80036E08 += 1;
      }
    }
  }
}
