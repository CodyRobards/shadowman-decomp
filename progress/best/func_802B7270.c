s32 func_801043F8(s32, s32, s32);
s32 func_802BA2D4(void);
extern s32 D_8007BD80;
extern s32 D_8007BD84;
extern s32 D_8007BD88;
typedef struct 
{
  int field_0;
  unsigned char pad_4[4];
  int field_8;
  unsigned char pad_C[8];
  signed char field_14;
  unsigned char pad_15[19];
  int field_28;
} __repair_record_temp_v1;
typedef struct 
{
  char pad0[0x15];
  s8 m15;
} Rec_func_802B7270_temp_a0;
typedef struct 
{
  char pad0[0x16];
  s8 m16;
  char pad17[0x5];
  s32 m1C;
  s32 m20;
  s32 m24;
} Rec_func_802B7270_temp_v0_2;
inline static __repair_record_temp_v1 *inline_fn(void *arg0)
{
  return (__repair_record_temp_v1 *) arg0;
}

void func_802B7270(void)
{
  s32 temp_v0;
  s32 var_t0;
  u32 var_a1;
  u32 var_a2;
  void *temp_a0;
  void *temp_v0_2;
  D_8007BD88 = 0;
  temp_v0 = func_801043F8(0x960, 2, 0);
 do { var_a2 = 0; var_a1 = 0; } while (0);
  var_t0 = 0x30;
  do
  {
    D_8007BD84 = temp_v0; D_8007BD80 = temp_v0;
    do
    {
      temp_a0 = var_a1 + D_8007BD84; inline_fn(temp_a0)->field_14 = 0;
      do
      {
        inline_fn(temp_a0)->field_28 = (s32) (D_8007BD84 + var_t0); inline_fn(temp_a0)->field_0 = 0; inline_fn(temp_a0)->field_8 = 0; temp_a0 = var_a1 + D_8007BD84;
        ((Rec_func_802B7270_temp_a0 *) temp_a0)->m15 = 0; temp_v0_2 = var_a1 + D_8007BD84;
        ((Rec_func_802B7270_temp_v0_2 *) temp_v0_2)->m16 = 0;
        ((Rec_func_802B7270_temp_v0_2 *) temp_v0_2)->m1C = 0;
        ((Rec_func_802B7270_temp_v0_2 *) temp_v0_2)->m20 = 0;
        ((Rec_func_802B7270_temp_v0_2 *) temp_v0_2)->m24 = 0;
        *((s8 *) (((char *) (var_a1 + D_8007BD84)) + 0x17)) = 0; var_a2 += 1;
        *((s8 *) (((char *) (var_a1 + D_8007BD84)) + 0x18)) = 0; var_t0 += 0x30;
        *((s8 *) (((char *) (var_a1 + D_8007BD84)) + 0x19)) = 0; var_a1 += 0x30;
      }
      while (0);
    }
    while (var_a2 < 0x31U);
    *((s32 *) (((char *) ((var_a2 * 0x30) + D_8007BD84)) + 0x28)) = 0;
  }
  while (0);
  func_802BA2D4();
}
