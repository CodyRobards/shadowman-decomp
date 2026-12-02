s32 func_8027003C();
s32 func_8027006C();
s32 func_8027206C(s32, volatile unsigned long long);
extern void *D_8007AFF8;
void func_802886B8(void)
{
  func_8027003C();
  *((s32 *) (((char *) D_8007AFF8) + 0x48)) = (s32) ((*((s32 *) (((char *) D_8007AFF8) + 0x48))) | 0x10);
  *((s32 *) (((char *) D_8007AFF8) + 0x44)) = (s32) ((*((s32 *) (((char *) D_8007AFF8) + 0x44))) | 0x22088);
  func_8027206C(6, 0x4B);
  func_8027006C();
}

