void func_802DA134(void *, void *, s32, s32);
s8 *func_8011BA20(s8 *, s8, s32);
s32 func_802DA048(u8);
s32 func_80116EB0(void *, void *, s32);
s32 func_80116D80(void *, void *, s32);
s32 func_802D9EC4(s32);
void func_802295C0(void *, s32);
void func_802D85E8(void *);
extern u8 D_8007DC30[];
extern u8 D_8005901C[];
extern u8 D_80046380[];
extern u8 D_2D6DB4[];
extern s32 D_8007DC10;
extern s32 D_8007E03C;
extern s32 D_8007E050;
extern s32 D_8007E044;
extern s32 D_8007E038;
extern u8 D_8007DC15;
volatile char func_802D928C(void *arg0)
{
    s32 *__base_D_8007E044;
  s32 sp10[2];
  s8 sp1A[4];
  s32 sp30[8];
  s32 temp;
  s32 idx;
  s32 result;
  func_802DA134(D_2D6DB4, sp1A + 4, 0x3531, 0x4E534445);
  func_8011BA20(sp1A + 2, 0, 4);
  sp1A[2] = func_802DA048(D_8007DC30[0x3EA]);
  D_8007DC10 = 5;
  *((void **) (((u8 *) (&D_8007DC10)) + 0x14)) = sp10;
  *((void **) (((u8 *) (&D_8007DC10)) + 0x10)) = sp30;
  func_80116EB0(D_8005901C, D_80046380, 1);
  func_80116D80(D_8007DC30, &temp, 1);
  *((s32 *) (((u8 *) (&D_8007DC10)) + 8)) = 0x4900; result = func_802D9EC4(temp); idx = result - 2;
  if (((u32) idx) < 6)
  {
    switch (idx)
    {
      case 0:
        func_802295C0(arg0, D_8007E03C);
        break;

      case 1:
        func_802295C0(arg0, D_8007E050);
        break;

      __base_D_8007E044 = &D_8007E044;
      case 2:
        func_802295C0(arg0, (*(&D_8007E044)));
        break;

      case 3:
        func_802295C0(arg0, (*__base_D_8007E044));
        break;

      case 4:
        func_802295C0(arg0, D_8007E038);
        break;

      default:
        break;

    }

  }
  else
  {
    func_802D85E8(arg0);
  }
}

