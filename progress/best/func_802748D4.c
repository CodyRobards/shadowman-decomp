extern u8 D_212078[];
extern u8 *D_8007AFF8;
u32 func_80113AD0(void);
s32 func_8026F078(s32);
void func_80270090(s32);
void func_8027206C(s16, s16);
inline static int inline_fn(u8 arg0, int arg1)
{
  return (arg0 & arg1) * 100;
}

void func_802748D4(s32 arg0, u8 arg1)
{
    u8 *__base_D_212078;
  u8 *ent;
  f32 r;
  u16 var;
  u8 *temp;
  if ((func_8026F078(2) & 0xFF) != 1)
  {
    __base_D_212078 = D_212078;
    temp = __base_D_212078 + (D_8007AFF8[0x40] * 0x6C);
    ent = temp;
    r = *((f32 *) (D_8007AFF8 + 0x80));
    var = 2;
    if ((!(r < ((*((f32 *) (ent + 0x14))) * (*((f32 *) (ent + 0x14)))))) && (!(((*((f32 *) (ent + 0x18))) * (*((f32 *) (ent + 0x18)))) < r)))
    {
      if (!((*((u32 *) (D_8007AFF8 + 0x44))) & 0x400))
      {
        u16 var_a1;
        s32 divisor;
        void *temp_v0;
        var_a1 = 0;
        if ((arg1 & 0xFF) >= 2)
        {
          u16 m;
          divisor = (s32)(inline_fn(arg1, 0xFF) - 1);
          m = (u16) (func_80113AD0() % divisor);
          var_a1 = m / 100;
        }
        temp_v0 = (void *)(((var_a1 & 0xFFFF) * 4) + arg0);
        func_8027206C(*((s16 *) ((s8 *)temp_v0)), *((s16 *) (((s8 *)temp_v0) + 2)));
        var = 10;
        goto block_7;
      }
    }
    else
    {
block_7:
      func_80270090(var);
    }
  }
}
