s32 func_80107D8C(s32, s32, s32, s32);
s32 func_8021FB8C(s32, s32, s16, s16, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
s32 func_80229F98(s32 *);
s32 func_8022DDD0(s32, s32, s32, s32, s32);
s32 func_8022DEA0();
s32 func_8022DEB0();
s32 func_8022F084();
s32 func_80230DF8(s32);
s32 func_802DA9F0(u8);
extern s32 D_2D8010;
extern s32 D_8000031C;
extern s16 D_8002C110;
extern s16 D_8002C112;
extern s8 D_8002C1BC;
extern s32 D_80046008;
extern s32 *D_80052778;
extern void *D_80056998;
extern s32 D_8007DB68;
extern u8 D_8007DC04;
inline static void *inline_fn(void *arg0, int arg1)
{
  return arg0 + arg1;
}

void func_802D7DD0(void)
{
  void *__repair_gptr0;
  void *temp_a1_2;
  void *temp_a2;
  void *temp_v0;
  void *temp_v1;
  void *temp;
  func_80230DF8(1);
  func_8022F084();
  {
    void *temp;
    __repair_gptr0 = D_80056998;
    temp = inline_fn(__repair_gptr0, 8);
    temp_v0 = temp;
    *((s32 *) inline_fn((s8 *) __repair_gptr0, 0)) = 0xE7000000;
    *((s32 *) inline_fn((s8 *) D_80056998, 4)) = 0;
    __repair_gptr0 = (void *) temp_v0; __repair_gptr0 = (void *) inline_fn((char *) __repair_gptr0, (s32) 8);
    *((s32 *) inline_fn((s8 *) temp_v0, 4)) = 0x200004;
    temp = inline_fn(temp_v0, 0x10);
    temp_a2 = temp;
    D_80056998 = temp_v0;
    D_80056998 = __repair_gptr0;
    *((s32 *) inline_fn((s8 *) D_80056998, 8)) = 0xD9FFFFFF;
    *((s32 *) inline_fn((s8 *) temp_v0, 8)) = 0xE2001D00;
    *((s32 *) inline_fn((s8 *) __repair_gptr0, 4)) = 4;
    temp_a1_2 = inline_fn(temp_v0, 0x18);
    *((s32 *) inline_fn((s8 *) temp_v0, 0x10)) = 0xE3000C00;
    *((s32 *) inline_fn((s8 *) temp_a2, 4)) = 0x80000;
    temp_v1 = inline_fn(temp_v0, 0x20);
    D_80056998 = temp_a2;
    D_80056998 = temp_a1_2;
    D_80056998 = temp_v1;
    *((s32 *) inline_fn((s8 *) temp_v0, 0x18)) = 0xFC119623;
    *((s32 *) inline_fn((s8 *) temp_a1_2, 4)) = 0xFF2FFFFF;
    *((s32 *) inline_fn((s8 *) temp_v0, 0x20)) = 0xE200001C;
    *((s32 *) inline_fn((s8 *) temp_v1, 4)) = 0x504240;
    D_80056998 = inline_fn(temp_v0, 0x28);
  }
  if (((*((s32 *) inline_fn((s8 *) (&D_8007DB68), 0xC))) & 0x7F00) != 0x200)
  {
    func_8021FB8C(0, 0, D_8002C110, D_8002C112, 0x140, 0xF0, (*((s32 *) inline_fn((s8 *) (&D_8007DB68), 8))) + 0x200, *((s32 *) inline_fn((s8 *) (&D_8007DB68), 8)), 0, 1, 0xFF, 0xFF, 0xFF, 0xFF);
    *((u8 *) inline_fn((s8 *) (&D_8007DB68), 0xF)) = 0U;
  }
  else
  {
    *((u8 *) inline_fn((s8 *) (&D_8007DB68), 0xF)) = 0U;
  }
  if (!(func_8022DEA0() & 0xFF))
  {
    if ((*((s32 *) inline_fn((s8 *) (&D_8007DB68), 0xC))) & 0x7F00)
    {
      D_8002C1BC = 1;
      D_80052778 = &D_2D8010;
      *((u16 *) inline_fn((s8 *) (&D_8000031C), 4)) = (u16) (*((*((u16 *) inline_fn((s8 *) (&D_8000031C), 4))) + (&D_80046008)));
    }
    else
      if (func_80229F98(&D_8000031C) == 0)
    {
      func_8022DDD0(4, 0x3C, 0, 0, 0);
      if (D_8007DC04 != 5)
      {
        func_80107D8C(0x3C, -1, 0, 0);
      }
      *((s32 *) inline_fn((s8 *) (&D_8007DB68), 0xC)) = (s32) (((*((s32 *) inline_fn((s8 *) (&D_8007DB68), 0xC))) & (~0x7F00)) | 0x100);
    }
  }
  if ((*((u8 *) inline_fn((s8 *) (&D_8007DB68), 0xF))) != 0)
  {
    func_802DA9F0(*((u8 *) inline_fn((s8 *) (&D_8007DB68), 0xF)));
  }
  func_8022DEB0();
}

