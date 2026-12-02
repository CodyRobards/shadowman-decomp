extern s32 D_212078[];
extern void *D_8006A4FC;
extern s32 D_8006A510[];
extern void *D_8007AFF8;
extern f32 m2c_dummy_f32;
extern s32 func_802403D4(s32 *, s32 *, s32, s32);
extern void func_80273868(void *, s32 *);
typedef struct 
{
  f32 v;
} Field_f32;
typedef struct 
{
  s16 v;
} Field_s16;
typedef struct 
{
  s32 v;
} Field_s32;
typedef struct 
{
  u8 v;
} Field_u8;
f32 func_80273A60(s32 arg0, f32 arg1, s32 arg2)
{
  s32 sp20[3];
  s32 *__base_D_212078;
  s32 sp10[3];
  s32 temp_a3;
  f32 temp_fs0;
  temp_a3 = ((Field_s32 *) (((u8 *) D_8006A4FC) + 0x24))->v;
  do
  {
    sp10[1] = ((Field_s32 *) (((u8 *) D_8006A4FC) + 0x28))->v;
    sp10[2] = ((Field_s32 *) (((u8 *) D_8006A4FC) + 0x2C))->v;
    sp10[0] = temp_a3;
    do
    {
      sp20[0] = sp10[0];
      do
      {
        __base_D_212078 = D_212078;
        sp10[1] += *((s32 *) ((((u8 *) __base_D_212078) + (((Field_u8 *) (((u8 *) D_8007AFF8) + 0x40))->v * 0x6C)) + 0x38));
        sp20[2] = sp10[2];
        do
        {
          sp20[1] = arg1 - (*((f32 *) 0x214138));
          func_802403D4(sp10, sp20, 0x3F800000, temp_a3);
          if (D_8006A510[0x78 / 4] != 0)
          {
            ((Field_s32 *) (((u8 *) D_8007AFF8) + 0xDC))->v = (s32) ((*((s32 *) (((u8 *) ((Field_s32 *) (((u8 *) D_8006A510) + 0x8C))->v) + 0x1C))) + ((*((u16 *) (((u8 *) ((Field_s32 *) (((u8 *) D_8006A510) + 0x90))->v) + 8))) * 0x10));
            ((Field_f32 *) (((u8 *) D_8007AFF8) + 0xD8))->v = ((Field_f32 *) (((u8 *) D_8006A510) + 0x84))->v;
            temp_fs0 = ((Field_f32 *) (((u8 *) D_8006A510) + 0x84))->v - (*((f32 *) ((((u8 *) __base_D_212078) + (((Field_u8 *) (((u8 *) D_8007AFF8) + 0x40))->v * 0x6C)) + 0x30)));
            ((Field_s16 *) (((u8 *) D_8007AFF8) + 0xE0))->v = (s16) (*((u8 *) (((u8 *) ((Field_s32 *) (((u8 *) D_8006A510) + 0x90))->v) + 2)));
            ((Field_f32 *) (((u8 *) D_8006A4FC) + 0x28))->v = temp_fs0;
            func_80273868(D_8007AFF8, D_8006A510);
            return temp_fs0;
          }
        }
        while (0);
      }
      while (0);
    }
    while (0);
  }
  while (0);
  temp_fs0 = *((f32 *) 0x21413C);
  ((Field_s32 *) (((u8 *) D_8007AFF8) + 0xDC))->v = 0;
  ((Field_f32 *) (((u8 *) D_8007AFF8) + 0xD8))->v = temp_fs0;
  return temp_fs0;
}

