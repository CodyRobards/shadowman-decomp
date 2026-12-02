#define F(base,off) (*(f32 *)((char *)(base)+(off)))
#define H(base,off) (*(u16 *)((char *)(base)+(off)))
extern s32 func_8021E81C();
extern s32 D_8002C1B0;
extern char D_80058E68[];
extern void *D_8005EA2C;
inline static char *inline_fn(void *arg0)
{
  return (char *) arg0;
}

inline static f32 inline_fn2(char *arg0)
{
  return *((f32 *) (arg0 + 0x24));
}

void func_8022E6D0(void *arg0, s32 arg1, s32 arg2, void *arg3)
{
  void *p8005EA2C_2;
  void *p8005EA2C;
  union 
  {
    unsigned char bytes[40];
    f32 s18_value;
    f32 s1c_value;
    struct 
    {
      unsigned char p[32];
      f32 value;
    } s20;
    struct 
    {
      unsigned char p[40];
      u16 value;
    } s28;
    struct 
    {
      unsigned char p[42];
      u16 value;
    } s2a;
    struct 
    {
      unsigned char p[44];
      u16 value;
    } s2c;
  } frame;
  f32 temp_ft0;
  f32 temp_ft0f;
  f32 temp_ft1;
  f32 temp_fv0;
  f32 temp_fv1f;
  s32 var_a3;
  void *temp_v0;
  void *var_a2;
  var_a3 = 0;
  if (D_8002C1B0 != 0)
  {
    void *temp;
    do
    {
      p8005EA2C_2 = D_8005EA2C;
      p8005EA2C = p8005EA2C_2;
    }
    while (0);
    temp_fv1f = *((f32 *) (inline_fn(arg3) + 0));
    do
    {
      do
      {
        do
        {
          temp_ft1 = *((f32 *) (inline_fn(arg3) + 4));
        }
        while (0);
      }
      while (0);
    }
    while (0);
    do
    {
      temp = p8005EA2C + 0x3C; temp_v0 = temp; temp_ft0f = *((f32 *) (inline_fn(arg3) + 8));
      p8005EA2C_2 = D_8005EA2C;
      *((f32 *) (inline_fn(&frame.s18_value) + 4)) = (((temp_fv1f * (*((f32 *) (inline_fn(temp_v0) + 0xC)))) + (temp_ft1 * (*((f32 *) (inline_fn(temp_v0) + 0x10))))) + (temp_ft0f * (*((f32 *) (inline_fn(temp_v0) + 0x14))))) + (*((f32 *) (inline_fn(temp_v0) + 0x28))); p8005EA2C = p8005EA2C_2;
    }
    while (0);
    temp_ft0 = (((temp_fv1f * (*((f32 *) (inline_fn(p8005EA2C) + 0x3C)))) + (temp_ft1 * (*((f32 *) (inline_fn(temp_v0) + 4))))) + (temp_ft0f * (*((f32 *) (inline_fn(temp_v0) + 8))))) + inline_fn2(inline_fn(temp_v0));
    var_a2 = arg0; frame.s18_value = temp_ft0;
    *((f32 *) (inline_fn(&frame.s18_value) + 8)) = (((temp_fv1f * (*((f32 *) (inline_fn(temp_v0) + 0x18)))) + (temp_ft1 * (*((f32 *) (inline_fn(temp_v0) + 0x1C))))) + (temp_ft0f * (*((f32 *) (inline_fn(temp_v0) + 0x20))))) + (*((f32 *) (inline_fn(temp_v0) + 0x2C)));
    do
    {
      p8005EA2C_2 = D_8005EA2C;
      p8005EA2C = p8005EA2C_2;
      temp_fv0 = frame.s1c_value * (*((f32 *) (inline_fn(p8005EA2C) + 0x104)));
      frame.s28.value = (u16) ((s32) temp_ft0); frame.s2c.value = (u16) ((s32) frame.s20.value); frame.s1c_value = temp_fv0; frame.s2a.value = (u16) ((s32) temp_fv0);
    }
    while (0);
    __repair_rows:
    {
      *((u16 *) (inline_fn(var_a2) + 0)) += frame.s28.value;
      *((u16 *) (inline_fn(var_a2) + 2)) += frame.s2a.value;
      var_a3++;
      *((u16 *) (inline_fn(var_a2) + 4)) += frame.s2c.value; var_a2 += 0x10;
    }

    if (var_a3 < 4)
    {
      goto __repair_rows;
    }
    func_8021E81C(arg0, 0, D_80058E68, 4, 2, ((char *) D_8002C1B0) + (arg1 * 0x10));
  }
}

