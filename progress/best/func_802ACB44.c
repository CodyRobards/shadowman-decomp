s32 func_80113AD0();
f32 func_8022EBE8(f32);
f32 func_8022EC3C(f32);
s32 func_8029B9F8(f32 *, f32 *, f32, f32, f32, s32, f32, s32);
void func_802A6448(void *);
void func_802A6808(void *);
extern f32 D_8007DB88;
typedef struct 
{
  unsigned char pad_0[44];
  float field_2C;
  float field_30;
  unsigned char pad_34[28];
  unsigned char field_50;
  signed char field_51;
  unsigned char pad_52[2];
  int field_54;
  unsigned int field_58;
  unsigned int field_5C;
} __repair_record_arg0;
inline static f32 inline_fn(f32 *arg0)
{
  return arg0[1];
}

void func_802ACB44(void *arg0)
{
  f32 vec[7];
  f32 fs0;
  f32 fs1;
  f32 fs1f;
  f32 fs0f;
  u32 i;
  ((__repair_record_arg0 *) arg0)->field_30 -= *((f32 *) (((s8 *) (&D_8007DB88)) + 4));
  if (((__repair_record_arg0 *) arg0)->field_30 <= 0.0f)
  {
    ((__repair_record_arg0 *) arg0)->field_30 = 0.0f;
  }
  if (((__repair_record_arg0 *) arg0)->field_51 == 0)
  {
    if (!(((__repair_record_arg0 *) arg0)->field_50 & 4))
    {
      func_802A6808(arg0);
    }
    fs1f = *((f32 *) 0x216628);
    fs1 = *((f32 *) 0x21662C);
    fs0f = *((f32 *) 0x216630);
    for (i = 0; i < 3; i++)
    {
      do
      {
        do
        {
          ((s32 *) vec)[0] = ((__repair_record_arg0 *) arg0)->field_54;
          ((u32 *) vec)[1] = ((__repair_record_arg0 *) arg0)->field_58;
        }
        while (0);
        ((u32 *) vec)[2] = ((__repair_record_arg0 *) arg0)->field_5C;
      }
      while (0);
      vec[0] += func_8022EBE8(fs1f);
      vec[2] += func_8022EBE8(fs1f);
      vec[1] = func_8022EC3C(fs1) + inline_fn(vec);
      vec[4] = func_8022EBE8(fs0f);
      vec[5] = func_8022EBE8(fs0f);
      vec[6] = func_8022EBE8(fs0f);
      fs0 = func_8022EC3C(fs1) + fs1;
      func_8029B9F8(vec, &vec[4], 0.98f, fs0, *((f32 *) 0x216634), 4, (f32) ((func_80113AD0() % 7) + 1), 2);
    }

    if ((((__repair_record_arg0 *) arg0)->field_30 <= 0.0f) && (((__repair_record_arg0 *) arg0)->field_50 & 4))
    {
      s32 r = func_80113AD0();
      f32 v = (f32) ((r % 128) + 0x80);
      ((__repair_record_arg0 *) arg0)->field_2C = v;
      ((__repair_record_arg0 *) arg0)->field_30 = v;
      ((__repair_record_arg0 *) arg0)->field_51 += 1;
      return;
    }
  }
  if (((__repair_record_arg0 *) arg0)->field_30 <= 0.0f)
  {
    func_802A6448(arg0);
  }
}

