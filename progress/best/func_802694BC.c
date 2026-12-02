s32 func_801186D0(s32 *, s32 *, s32);
s32 func_8021F8CC(f32, f32, void *, volatile short, s32, s32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
s32 func_80221CE8(s32 *, s32 *, s32, s16, s32, s32, f32, f32);
extern s32 D_100F80;
extern s32 D_20E204;
extern s32 D_8002D200;
extern s32 D_8002D204;
extern s32 D_80075AA8;
typedef struct 
{
  unsigned char pad_0[4];
  float field_4;
  unsigned char pad_8[4];
  unsigned int field_C;
  unsigned char pad_10[91];
  unsigned char field_6B;
  unsigned char pad_6C[28];
  int field_88;
} __repair_record_base;
s32 func_802694BC(void)
{
  union 
  {
    unsigned char b[24];
    struct 
    {
      s32 value;
    } sp40;
    struct 
    {
      unsigned char p[16];
      s32 value;
    } sp58;
  } frame;
  f32 fs0 = *((f32 *) 0x20E21C);
  f32 zero = 0.0f;
  s32 *base = &D_80075AA8;
  u8 b = (u8) ((__repair_record_base *) base)->field_6B;
  frame.sp58.value = b | 0x80808000;
  func_8021F8CC(*((f32 *) 0x20E220), ((__repair_record_base *) base)->field_4 + fs0, (void *) (&D_8002D204), 0x80808000, 0, 0, *((f32 *) (&D_8002D204)), *((f32 *) (&D_8002D204)), 0x18, 0x18, (*((s32 *) ((__repair_record_base *) base)->field_C)) + 0x200, *((s32 *) ((__repair_record_base *) base)->field_C), 0, 1, (s32) b, (s32) ((u8) frame.b[25]), (s32) ((u8) frame.b[26]), (s32) ((u8) frame.b[27]));
  func_801186D0(&frame.sp40.value, &D_20E204, ((__repair_record_base *) base)->field_88);
  func_80221CE8(&D_100F80, &frame.sp40.value, 0x32, (s16) ((s32) ((((__repair_record_base *) base)->field_4 + fs0) + (*((f32 *) 0x20E224)))), 0, *((s32 *) (&frame.sp58.value)), *((f32 *) 0x20E228), *((f32 *) 0x20E228));
  return 1;
}

