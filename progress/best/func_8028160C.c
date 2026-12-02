typedef struct { char p[0x34]; f32 f; char q[0x6C-0x38]; } Rec;
s32 func_80109918(void *a, s32 b, s32 c);
void func_8027003C(void);
void func_8027006C(void);
extern Rec D_212078[];
extern char *D_8006A4FC;
extern char *D_8007AFF8;
void func_8028160C(void)
{
  func_8027003C();
  *(f32 *)(D_8006A4FC + 0x28) -= *(f32 *)0x214B04;
  *(u32 *)(D_8007AFF8 + 0x44) |= 0x4080;
  *(s16 *)(D_8007AFF8 + 0xA0) = (s16)D_212078[*(u8 *)(D_8007AFF8 + 0x40)].f;
  *(u32 *)(D_8007AFF8 + 0x48) &= ~0x40;
  *(s32 *)(D_8007AFF8 + 0x108) = func_80109918(D_8006A4FC + 0x24, 0x7F, 0xE1);
  func_8027006C();
}
