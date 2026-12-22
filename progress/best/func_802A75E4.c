typedef struct 
{
  f32 x;
  f32 y;
  f32 z;
} F32x3;
extern F32x3 D_80036B1C;
extern f32 D_8005EA40;
extern f32 D_8005EA44;
extern f32 D_8005EA48;
extern f32 D_8005EA4C;
void func_802A64B0(void *, s32);
void func_80235F38(void *);
extern s32 D_80061A10;
extern s8 D_8007BD5C;
extern void *D_8007BD70;
extern f32 D_8007DB8C;
typedef struct 
{
  unsigned char pad_0[68];
  int field_44;
  unsigned char pad_48[8];
  unsigned char field_50;
  unsigned char pad_51[3];
  float field_54;
  float field_58;
  float field_5C;
  unsigned char pad_60[12];
  float field_6C;
  float field_70;
  float field_74;
} __repair_record_arg0;
inline static f32 inline_fn()
{
  return D_8005EA4C;
}

inline static float inline_fn2(f32 arg0, f32 arg1, f32 arg2, f32 arg3)
{
  return (arg0 * arg1) + (arg2 * arg3);
}

void func_802A75E4(void *arg0, void *arg1)
{
  F32x3 sp10;
  F32x3 sp20;
  F32x3 sp30;
  f32 *var_v0;
  f32 temp_fs0;
  f32 temp_fs0f;
  f32 temp_fs0f_2;
  f32 temp_fs1;
  f32 temp_ft0;
  f32 temp_fv0f;
  f32 temp_fv1;
  f32 temp_fv0;
  f32 temp_fv0f_3;
  f32 temp_ft2;
  f32 temp_ft3;
  f32 temp_fv1_2;
  f32 temp_fv1f;
  f32 temp_fv0f_4;
  var_v0 = &D_8007DB8C;
  if (((*((u8 *) (((s8 *) ((((__repair_record_arg0 *) arg0)->field_44 * 0x50) + (*((s32 *) (((s8 *) D_8007BD70) + 8))))) + 0x33))) & 2) || ((*((F32x3 *) (((s8 *) arg0) + 0x54)) = *((F32x3 *) (((s8 *) arg1) + 0xC)), *((F32x3 *) (((s8 *) arg0) + 0x6C)) = D_80036B1C, var_v0 = &D_8007DB8C, ((*((u8 *) (((s8 *) ((((__repair_record_arg0 *) arg0)->field_44 * 0x50) + (*((s32 *) (((s8 *) D_8007BD70) + 8))))) + 0x33))) & 2) != 0)))
  {
    sp20 = *((F32x3 *) (((s8 *) arg0) + 0x54));
    sp10 = sp20;
    temp_ft0 = ((__repair_record_arg0 *) arg0)->field_6C * (*var_v0);
    temp_fv0f = ((__repair_record_arg0 *) arg0)->field_70 * (*var_v0);
    temp_fv1 = ((__repair_record_arg0 *) arg0)->field_74 * (*var_v0);
    sp20.x += temp_ft0;
    sp20.y += temp_fv0f;
    sp20.z += temp_fv1;
    temp_fs0 = sqrtf(inline_fn2(temp_ft0, temp_ft0, temp_fv0f, temp_fv0f) + (temp_fv1 * temp_fv1));
    sp30.x = ((__repair_record_arg0 *) arg0)->field_6C / temp_fs0;
    sp30.y = ((__repair_record_arg0 *) arg0)->field_70 / temp_fs0;
    sp30.z = ((__repair_record_arg0 *) arg0)->field_74 / temp_fs0;
    temp_fs0f = (*((f32 *) (((s8 *) arg1) + 0x20))) * temp_fs0;
    ((__repair_record_arg0 *) arg0)->field_54 += sp30.x * temp_fs0f;
    ((__repair_record_arg0 *) arg0)->field_58 += sp30.y * temp_fs0f;
    ((__repair_record_arg0 *) arg0)->field_5C += sp30.z * temp_fs0f;
    temp_fs1 = *((f32 *) (((s8 *) ((((__repair_record_arg0 *) arg0)->field_44 * 0x50) + (*((s32 *) (((s8 *) D_8007BD70) + 8))))) + 0x28));
    D_80061A10 = *((s32 *) (((s8 *) arg1) + 4));
    { temp_fs0f_2 = temp_fs0 - temp_fs0f;
    { func_80235F38((void *) (*((s32 *) (((s8 *) arg1) + 8))));
    {
      f32 cosA, sinA, cosB, sinB, x, y, z;
      f32 x0, x1, y0, y1, z0, z1, z2, z3;
      { { x = sp30.x; } }
      cosA = D_8005EA44;
      do { x0 = x * cosA;
      sinA = D_8005EA4C;
      { { { z = sp30.z; } } }
      do { temp_ft3 = -sinA; } while (0);
      do { do { x1 = z * temp_ft3; } while (0); } while (0); } while (0);
      { { { y = sp30.y; } } }
      cosB = D_8005EA40;
      y0 = y * cosB;
      z0 = x * sinA;
      z1 = z * cosA;
      sinB = D_8005EA48;
      y1 = y * sinB;
      temp_fv0f_3 = z1 + z0;
      temp_fv0 = -sinB;
      z2 = temp_fv0f_3 * temp_fv0;
      z3 = temp_fv0f_3 * cosB;
      temp_ft2 = x0 + x1;
      temp_fv1_2 = -(y0 + z2);
      temp_fv1f = y1 + z3;
      temp_fv0 = temp_fv1_2 * temp_fv0 + temp_fv1f * cosB;
      temp_fv0f_4 = temp_ft2 * cosA + temp_fv0 * sinA;
      temp_fv0 = temp_ft2 * temp_ft3 + temp_fv0 * cosA;
      temp_fv1f = cosB * temp_fv1_2 + temp_fv1f * sinB;
    }
    ((__repair_record_arg0 *) arg0)->field_58 += (temp_fv1f * temp_fs0f_2) * temp_fs1;
    ((__repair_record_arg0 *) arg0)->field_54 += (temp_fv0f_4 * (temp_fs0 - temp_fs0f)) * temp_fs1;
    ((__repair_record_arg0 *) arg0)->field_70 = (f32) ((temp_fv1f * temp_fs0) * temp_fs1);
    ((__repair_record_arg0 *) arg0)->field_5C += (temp_fv0 * (temp_fs0 - temp_fs0f)) * temp_fs1;
    ((__repair_record_arg0 *) arg0)->field_6C = (f32) ((temp_fv0f_4 * temp_fs0) * temp_fs1);
    ((__repair_record_arg0 *) arg0)->field_74 = (f32) ((temp_fv0 * temp_fs0) * temp_fs1);
    if ((((__repair_record_arg0 *) arg0)->field_50 & 4) == 0)
    {
      func_802A64B0(arg0, 3);
    } } }
    D_8007BD5C = 1;
  }
}



