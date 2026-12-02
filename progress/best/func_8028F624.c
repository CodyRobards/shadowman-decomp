s32 func_802403D4();
extern s8 D_212078;
extern void *D_8006A4FC;
extern s32 D_8006A510;
extern void *D_8007AFF8;
typedef struct 
{
  unsigned char pad[220];
  int value;
} __repair_field_DC;
void func_8028F624(s32 arg0, f32 arg1, s32 arg2)
{
  void *__fence_p8006A4FC;
  void *p8006A4FC;
  s8 *__base_D_212078;
  s32 sp10[3];
  s32 sp20[4];
  s32 temp_a3;
  void **__base_D_8007AFF8;
  __base_D_8007AFF8 = &D_8007AFF8;
  p8006A4FC = D_8006A4FC;
  temp_a3 = *((s32 *) (((s8 *) p8006A4FC) + 0x24));
 do { p8006A4FC = D_8006A4FC; do { p8006A4FC = D_8006A4FC; sp10[2] = *((s32 *) (((s8 *) p8006A4FC) + 0x2C)); } while (0); sp10[0] = temp_a3; sp20[1] = sp10[0]; __base_D_212078 = &D_212078; sp10[1] += *((f32 *) (((s8 *) (((*((u8 *) (((s8 *) (*__base_D_8007AFF8)) + 0x40))) * 0x6C) + __base_D_212078)) + 0x38)); } while (0);
  sp20[3] = sp10[2];
  sp20[2] = arg1 - (*((f32 *) 0x2155F4));
  func_802403D4(sp10);
  if ((*((s32 *) (((s8 *) D_8006A510) + 0x78))) != 0)
  {
    ((__repair_field_DC *) (*__base_D_8007AFF8))->value = (s32) ((*((s32 *) (((s8 *) (*((s32 **) (((s8 *) D_8006A510) + 0x8C)))) + 0x1C))) + ((*((u16 *) (((s8 *) (*((s32 **) (((s8 *) D_8006A510) + 0x90)))) + 8))) * 0x10));
    *((f32 *) (((s8 *) (*__base_D_8007AFF8)) + 0xD8)) = (f32) (*((f32 *) (((s8 *) D_8006A510) + 0x84)));
    p8006A4FC = D_8006A4FC;
    *((s16 *) (((s8 *) (*__base_D_8007AFF8)) + 0xE0)) = (s16) (*((u8 *) (((s8 *) (*((s32 **) (((s8 *) D_8006A510) + 0x90)))) + 2)));
    *((f32 *) (((s8 *) p8006A4FC) + 0x28)) = (f32) ((*((f32 *) (((s8 *) D_8006A510) + 0x84))) - (*((f32 *) (((s8 *) (((*((u8 *) (((s8 *) (*__base_D_8007AFF8)) + 0x40))) * 0x6C) + __base_D_212078)) + 0x30))));
    return;
  }
  ((__repair_field_DC *) (*__base_D_8007AFF8))->value = 0;
  *((f32 *) (((s8 *) (*__base_D_8007AFF8)) + 0xD8)) = *((f32 *) ((f32 *) 0x2155F8));
}
