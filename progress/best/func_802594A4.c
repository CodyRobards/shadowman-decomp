typedef struct 
{
  f32 __repair_v[3];
} __repair_vec3;
extern void func_80239A3C(f32, f32);
extern f32 func_802403D4(void *, f32 *, s32, f32);
extern f32 D_8002D390[];
extern s32 jtbl_2038B0[];
typedef struct 
{
  unsigned char pad_0[28];
  float field_1C;
  unsigned char pad_20[4];
  float field_24;
  float field_28;
  float field_2C;
  unsigned char pad_30[60];
  void *field_6C;
  unsigned char pad_70[10];
  short field_7A;
} __repair_record_temp_s2;
inline static u8 *inline_fn(void *arg0)
{
  return (u8 *) arg0;
}

void *func_802594A4(void *arg0)
{
  f32 sp10[3];
  f32 sp20[3];
  f32 temp_a3;
  f32 temp_a3_2;
  f32 temp_fv0;
  f32 temp_fv1;
  u32 temp_v1;
  void *temp_s0;
  void *temp_s2;
  temp_s2 = *((void **) (inline_fn(arg0) + 8));
  temp_s0 = ((__repair_record_temp_s2 *) temp_s2)->field_6C;
  if (((__repair_record_temp_s2 *) temp_s2)->field_7A != 0)
  {
 do { temp_a3 = ((__repair_record_temp_s2 *) temp_s2)->field_24; *((f32 *) (inline_fn(temp_s0) + 0xC)) = temp_a3; *((f32 *) (inline_fn(temp_s0) + 0x10)) = ((__repair_record_temp_s2 *) temp_s2)->field_28; *((f32 *) (inline_fn(temp_s0) + 0x14)) = ((__repair_record_temp_s2 *) temp_s2)->field_2C;  *((f32 *) (inline_fn(temp_s0) + 4)) = *((f32 *) 0x2038A4);
 *((u32 *) temp_s0) = 6; if (((__repair_record_temp_s2 *) temp_s2)->field_7A == 1) { *((s32 *) (inline_fn(temp_s0) + 8)) = -1; } else { *((s32 *) (inline_fn(temp_s0) + 8)) = 1; } ((__repair_record_temp_s2 *) temp_s2)->field_7A = 0; sp10[0] = 0.0f; sp10[1] = 0.0f; sp10[2] = -(((*((f32 *) (inline_fn(temp_s0) + 4))) - (*((f32 *) 0x2038A8))) * ((f32) (*((s32 *) (inline_fn(temp_s0) + 8))))); func_80239A3C(((__repair_record_temp_s2 *) temp_s2)->field_1C, temp_a3); temp_fv1 = ((sp10[0] * D_8002D390[0]) + (sp10[1] * D_8002D390[1])) + (sp10[2] * D_8002D390[2]); sp20[0] = temp_fv1; sp20[1] = ((sp10[0] * D_8002D390[3]) + (sp10[1] * D_8002D390[4])) + (sp10[2] * D_8002D390[5]); sp20[2] = ((sp10[0] * D_8002D390[6]) + (sp10[1] * D_8002D390[7])) + (sp10[2] * D_8002D390[8]); ((__repair_record_temp_s2 *) temp_s2)->field_24 = temp_fv1 + (*((f32 *) (inline_fn(temp_s0) + 0xC))); } while (0);
    ((__repair_record_temp_s2 *) temp_s2)->field_28 = sp20[1] + (*((f32 *) (inline_fn(temp_s0) + 0x10)));
    ((__repair_record_temp_s2 *) temp_s2)->field_2C = sp20[2] + (*((f32 *) (inline_fn(temp_s0) + 0x14)));
    *((__repair_vec3 *) (inline_fn(temp_s0) + 0xC)) = *((__repair_vec3 *) (inline_fn(temp_s2) + 0x24));
    temp_a3_2 = *((f32 *) (inline_fn(temp_s0) + 0xC));
    sp10[0] = (int) temp_a3_2;
    sp10[1] = *((f32 *) (inline_fn(temp_s0) + 0x10));
    sp10[2] = *((f32 *) (inline_fn(temp_s0) + 0x14));
    sp10[1] -= *((f32 *) 0x2038AC);
    temp_fv0 = func_802403D4(inline_fn(temp_s0) + 0xC, sp10, 0x3F800000, *((f32 *) (inline_fn(temp_s0) + 0xC)));
    *((f32 *) (inline_fn(temp_s0) + 0x1C)) = temp_fv0;
    *((f32 *) (inline_fn(temp_s0) + 4)) = (f32) ((s32) temp_fv0);
    ((__repair_record_temp_s2 *) temp_s2)->field_28 = ((__repair_record_temp_s2 *) temp_s2)->field_28 - (*((f32 *) (inline_fn(temp_s0) + 0x1C)));
  }
  temp_v1 = *((u32 *) temp_s0);
  if (temp_v1 >= 6)
  {
    return (void *) jtbl_2038B0;
  }
  return (void *) (*((s32 *) ((temp_v1 << 2) + inline_fn(jtbl_2038B0))));
}
