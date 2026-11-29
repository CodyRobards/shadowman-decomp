u16 func_801043F8(s32, s32, s32);
void *func_8010B5CC(s32, s32);
s32 func_8026F6BC(s32);
s32 func_8027003C();
s32 func_8027006C(void);
s32 func_80270090(s32);
s32 func_8027206C(s32, s32);
extern s32 D_278900;
extern s32 D_800313F8;
extern s32 D_8003188C;
extern s32 D_800318E4;
extern s32 D_80045930;
extern s16 D_8004EC28;
extern s8 D_8004EC84;
extern s32 D_8004ECB8;
extern s32 D_8004ED60;
extern void *D_8006A4FC;
extern s32 D_8007AFE0;
extern void *D_8007AFF8;
extern s32 D_8007B018;
extern void *D_8007B0C0;
extern s32 D_8007B0C8;
extern s32 D_8007B0D8;
typedef struct 
{
  unsigned char pad_0[24];
  int field_18;
  int field_1C;
  int field_20;
  float field_24;
  float field_28;
  float field_2C;
} __repair_record_D_8006A4FC;
inline static char *inline_fn(void *arg0)
{
  return (char *) arg0;
}

void func_80278B74(s32 arg0)
{
  s32 temp_a1;
  s32 temp_a2;
  u16 temp_v0;
  u32 temp_v0_2;
  void *temp_v0_3;
  do
  {
    func_8027003C();
  }
  while (0);
  *((s32 *) (inline_fn(&D_80045930) + 0x134)) = arg0;
  temp_a2 = *((s32 *) (inline_fn(D_8007AFF8) + 0x10C));
  *((s8 *) (inline_fn(&D_8007AFE0) + 1)) = 0;
  *((s32 *) (inline_fn(&D_80045930) + 0x138)) = temp_a2;
  func_8027206C(0xF, 0);
  *((s32 *) (inline_fn(D_8007AFF8) + 0x44)) = (s32) ((*((s32 *) (inline_fn(D_8007AFF8) + 0x44))) | 0x0200208A);
  temp_v0 = func_801043F8(0x168, 2, 0);
  *((u16 *) (inline_fn(D_8007AFF8) + 0x94)) = temp_v0;
  temp_v0_2 = temp_v0 >> 0x10;
  do
  {
    *((s16 *) (inline_fn(D_8007AFF8) + 0x92)) = (s16) temp_v0_2;
  }
  while (0);
  temp_v0_2 &= 0xFFFF;
  temp_v0_3 = func_8010B5CC(temp_v0 & 0xFFFF, temp_v0_2);
  D_8007B0C0 = temp_v0_3;
  D_8004EC28 = -1;
  *((s8 *) (inline_fn(temp_v0_3) + 0)) = 4;
  D_8004EC84 = 0;
  func_80270090(2);
  func_8026F6BC(0x2E);
  func_8026F6BC(7);
  *((u16 *) (inline_fn(D_8007AFF8) + 0x9E)) = (u16) (*((u16 *) (inline_fn(D_8007AFF8) + 0x5A)));
  *((s16 *) (inline_fn(temp_v0_3) + 0x28)) = -3;
  *((void **) (inline_fn(temp_v0_3) + 0x104)) = (void *) (temp_v0_3 + 0x74);
  *((s8 *) (inline_fn(temp_v0_3) + 0x58)) = 7;
  *((s8 *) (inline_fn(temp_v0_3) + 0x57)) = 0x2E;
  *((s8 *) (inline_fn(temp_v0_3) + 0x5A)) = 0x2E;
  *((s8 *) (inline_fn(temp_v0_3) + 0x5B)) = 0x2E;
  *((s8 *) (((char *) temp_v0_3) + 0x65)) = 0xD;
  *((s8 *) (inline_fn(temp_v0_3) + 0x56)) = 7;
  *((s8 *) (inline_fn(temp_v0_3) + 0x59)) = 7;
  *((s32 **) (inline_fn(temp_v0_3) + 0x68)) = &D_800313F8;
  *((s32 *) (inline_fn(temp_v0_3) + 0x78)) = (s32) (*((s32 *) (inline_fn(temp_v0_3) + 0x7C)));
  temp_a1 = *(((*((s16 *) 0x2123D4)) * 4) + (&D_8007B018));
  *((s32 **) (inline_fn(temp_v0_3) + 0x70)) = &D_8003188C;
  *((s32 *) (((char *) temp_v0_3) + 0x130)) = -1;
  *((s32 **) (inline_fn(temp_v0_3) + 0x3C)) = &D_8004ED60;
  *((s32 **) (((char *) temp_v0_3) + 0x44)) = &D_8004ECB8;
  *((s8 *) (inline_fn(temp_v0_3) + 0x4A)) = 8;
  *((s8 *) (((char *) temp_v0_3) + 0x4B)) = 0x32;
  *((s8 *) (((char *) temp_v0_3) + 0x4C)) = 0x11;
  *((s32 **) (inline_fn(temp_v0_3) + 0x120)) = &D_800318E4;
  *((s32 *) (((char *) temp_v0_3) + 0x134)) = 0;
  *((s32 *) (inline_fn(temp_v0_3) + 0x6C)) = temp_a1;
  ((__repair_record_D_8006A4FC *) D_8006A4FC)->field_24 = (f32) (*((f32 *) 0x21436C));
  ((__repair_record_D_8006A4FC *) D_8006A4FC)->field_28 = (f32) (*((f32 *) 0x214370));
  ((__repair_record_D_8006A4FC *) D_8006A4FC)->field_2C = (f32) (*((f32 *) 0x214374));
  *((f32 *) (((char *) (&D_8007B0C8)) + 0)) = (f32) ((__repair_record_D_8006A4FC *) D_8006A4FC)->field_24;
  *((f32 *) (inline_fn(&D_8007B0C8) + 4)) = (f32) ((__repair_record_D_8006A4FC *) D_8006A4FC)->field_28;
  *((f32 *) (((char *) (&D_8007B0C8)) + 8)) = (f32) ((__repair_record_D_8006A4FC *) D_8006A4FC)->field_2C;
  *((s32 *) (inline_fn(&D_8007B0D8) + 0)) = (s32) ((__repair_record_D_8006A4FC *) D_8006A4FC)->field_18;
  *((s32 *) (((char *) (&D_8007B0D8)) + 4)) = (s32) ((__repair_record_D_8006A4FC *) D_8006A4FC)->field_1C;
  *((s32 *) (((char *) (&D_8007B0D8)) + 8)) = (s32) ((__repair_record_D_8006A4FC *) D_8006A4FC)->field_20;
  *((s32 **) (inline_fn(temp_v0_3) + 0x124)) = &D_278900;
  func_8027006C();
}

