s32 func_80234CDC();
s32 func_80234CE8(void *, s32);
s32 func_8023567C(s32 *, f32);
s32 func_80239A3C(f32);
s32 func_802657F8();
extern s32 D_8002D390;
extern s32 D_8003A4F4;
extern s32 D_800453D8;
extern s16 D_8007551C;
extern s32 D_80075568;
extern s32 D_8007BE08;
typedef struct { f32 x, y, z; } Vec3f;
#define sp ((char *)sp_buf - 0x10)
inline static s32 *inline_fn()
{
  return &D_80075568;
}

typedef struct {
    char pad0[0x4];
    f32 m4;
    f32 m8;
    f32 mC;
    f32 m10;
    f32 m14;
    f32 m18;
    f32 m1C;
    f32 m20;
    f32 m24;
} Rec_func_802BAC20_hoist_D_800453D8;

s32 func_802BAC20(f32 arg0, f32 arg1)
{
  s32 *__base_D_8003A4F4;
  unsigned char *__repair_addr;
  s32 *hoist_D_800453D8;
  u8 sp_buf[44];
  f32 temp_ft0_1;
  f32 temp_ft0_2;
  f32 temp_ft0f;
f32 __repair_phase_temp_ft0f;
  f32 temp_ft2f;
f32 __repair_phase_temp_ft2f;
  f32 temp_fv0_2;
  f32 temp_fv0f;
  f32 temp_fv0f_2;
  f32 temp_fv1;
  f32 temp_fv1_1;
  f32 temp_fv1f;
  void *temp_s3;
  s32 *temp;
  f32 temp2;
  *(Vec3f *)((char *)sp + 0x30) = *(Vec3f *)((char *)inline_fn() + 0x24);
  *((f32 *) (((char *) sp) + 0x10)) = 0.0f;
  *((f32 *) (((char *) sp) + 0x14)) = 0;
  *((f32 *) (((char *) sp) + 0x18)) = arg1;
  temp = (s32 *) ((char *) inline_fn() + 0x24);
  temp_s3 = temp;
  __base_D_8003A4F4 = &D_8003A4F4;
  __repair_addr = (char *) __base_D_8003A4F4 + (D_8007551C * 0x38);
  temp2 = *(volatile f32 *)(sp + 0x10);
  { if ((*((f32 *) (((char *) __repair_addr) + 0x14))) < temp2)
  {
    *((f32 *) (((char *) sp) + 0x18)) = -arg1;
  } }
  func_80239A3C(*((f32 *) (((char *) inline_fn()) + 0x1C)));
  {
    volatile Vec3f *in = (volatile Vec3f *)(sp + 0x10);
    volatile Vec3f *out = (volatile Vec3f *)(sp + 0x20);
    const Vec3f *m = (const Vec3f *)&D_8002D390;
    f32 x = in->x;
    f32 y = in->y;
    f32 z = in->z;
    f32 xx = (x * m[0].x + y * m[0].y) + z * m[0].z;
    f32 yy = (x * m[1].x + y * m[1].y) + z * m[1].z;
    f32 zz = (m[2].x * x + y * m[2].y) + z * m[2].z;
    f32 scale = *(const f32 *)0x217F54;
    temp_ft0_1 = -xx * scale;
    hoist_D_800453D8 = &D_800453D8;
    ((Rec_func_802BAC20_hoist_D_800453D8 *) hoist_D_800453D8)->m20 = arg0;
    ((Rec_func_802BAC20_hoist_D_800453D8 *) hoist_D_800453D8)->m14 = arg0;
    ((Rec_func_802BAC20_hoist_D_800453D8 *) hoist_D_800453D8)->m4 = *(f32 *)((char *)inline_fn() + 0x24);
    ((Rec_func_802BAC20_hoist_D_800453D8 *) hoist_D_800453D8)->m8 = *(f32 *)((char *)inline_fn() + 0x28);
    ((Rec_func_802BAC20_hoist_D_800453D8 *) hoist_D_800453D8)->mC = *(f32 *)((char *)inline_fn() + 0x2C);
    out->x = xx;
    out->y = yy;
    temp_ft2f = -zz * scale;
    out->y = arg0;
    out->z = zz;
  }
  ((Rec_func_802BAC20_hoist_D_800453D8 *) hoist_D_800453D8)->m1C = temp_ft0_1;
  ((Rec_func_802BAC20_hoist_D_800453D8 *) hoist_D_800453D8)->m10 = temp_ft0_1;
  ((Rec_func_802BAC20_hoist_D_800453D8 *) hoist_D_800453D8)->m24 = temp_ft2f;
  ((Rec_func_802BAC20_hoist_D_800453D8 *) hoist_D_800453D8)->m18 = temp_ft2f;
  func_80234CDC();
  func_80234CE8(temp_s3, *((s32 *) (((char *) hoist_D_800453D8) + 0)));
  func_802657F8();
  func_8023567C(hoist_D_800453D8, temp2);
  *((f32 *) (((char *) hoist_D_800453D8) + 0x20)) = temp2;
  temp_fv1_1 = *((f32 *) 0x217F58);
  temp_fv0f_2 = ((f32) (*((f32 *) (((char *) sp) + 0x20))));
  temp_fv0f_2 *= temp_fv1_1;
  *((f32 *) (((char *) hoist_D_800453D8) + 0x14)) = temp2;
  temp_fv1 = temp_fv1_1 * (*((f32 *) (((char *) sp) + 0x28)));
  *((f32 *) (((char *) inline_fn()) + 0x24)) = *((f32 *) (((char *) hoist_D_800453D8) + 0x48));
  *((f32 *) (((char *) inline_fn()) + 0x28)) = *((f32 *) (((char *) hoist_D_800453D8) + 0x4C));
  *((f32 *) (((char *) inline_fn()) + 0x2C)) = *((f32 *) (((char *) hoist_D_800453D8) + 0x50));
  *((f32 *) (((char *) hoist_D_800453D8) + 4)) = *((f32 *) (((char *) hoist_D_800453D8) + 0x48));
  *((f32 *) (((char *) hoist_D_800453D8) + 0xC)) = *((f32 *) (((char *) hoist_D_800453D8) + 0x50));
  *((f32 *) (((char *) hoist_D_800453D8) + 0x1C)) = temp_fv0f_2;
  *((f32 *) (((char *) hoist_D_800453D8) + 0x24)) = temp_fv1;
  *((f32 *) (((char *) hoist_D_800453D8) + 0x10)) = temp_fv0f_2;
  *((f32 *) (((char *) hoist_D_800453D8) + 8)) = *((f32 *) (((char *) hoist_D_800453D8) + 0x4C));
  *((f32 *) (((char *) hoist_D_800453D8) + 0x18)) = temp_fv1;
  func_80234CDC();
  func_80234CE8(temp_s3, *((s32 *) (((char *) hoist_D_800453D8) + 0)));
  func_802657F8();
  func_8023567C(hoist_D_800453D8, temp2);
  __repair_phase_temp_ft0f = (*((f32 *) (((char *) hoist_D_800453D8) + 0x48))) - (*((f32 *) (((char *) sp) + 0x30)));
  *((f32 *) (((char *) inline_fn()) + 0x24)) = *((f32 *) (((char *) hoist_D_800453D8) + 0x48));
  *((f32 *) (((char *) inline_fn()) + 0x28)) = *((f32 *) (((char *) hoist_D_800453D8) + 0x4C));
  *((f32 *) (((char *) inline_fn()) + 0x2C)) = *((f32 *) (((char *) hoist_D_800453D8) + 0x50));
  temp_ft0_2 = (*((f32 *) (((char *) hoist_D_800453D8) + 0x4C))) - (*((f32 *) (((char *) sp) + 0x34)));
  temp_fv1f = (*((f32 *) (((char *) hoist_D_800453D8) + 0x50))) - (*((f32 *) (((char *) sp) + 0x38)));
  __repair_phase_temp_ft2f = *((f32 *) 0x217F5C);
  if (!(__repair_phase_temp_ft2f < fabsf(temp_ft0_2 - arg0)))
  {
    if (!(__repair_phase_temp_ft2f < fabsf(__repair_phase_temp_ft0f - ((f32) (*((f32 *) (((char *) sp) + 0x20)))))))
    {
      if (__repair_phase_temp_ft2f < fabsf(temp_fv1f - (*((f32 *) (((char *) sp) + 0x28)))))
      {
        *(Vec3f *)((char *)inline_fn() + 0x24) = *(Vec3f *)((char *)sp + 0x30);
        __shared_return_0:
    return 0;
      }
      *((f32 *) (((char *) (&D_8007BE08)) + 0)) = (*((f32 *) (((char *) (&D_8007BE08)) + 0))) + __repair_phase_temp_ft0f;
      *((f32 *) (((char *) (&D_8007BE08)) + 4)) = (*((f32 *) (((char *) (&D_8007BE08)) + 4))) + temp_ft0_2;
      *((f32 *) (((char *) (&D_8007BE08)) + 8)) = (*((f32 *) (((char *) (&D_8007BE08)) + 8))) + temp_fv1f;
      return 1;
    }
    *(Vec3f *)((char *)inline_fn() + 0x24) = *(Vec3f *)((char *)sp + 0x30);
    goto __shared_return_0;
  }
  *(Vec3f *)((char *)inline_fn() + 0x24) = *(Vec3f *)((char *)sp + 0x30);
  goto __shared_return_0;
}
#undef sp
