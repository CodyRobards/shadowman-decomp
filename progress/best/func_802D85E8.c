extern u8 D_80000325;
extern u8 D_8000031C[];
extern u8 D_80075B13;
extern u8 D_80074BB3;
extern u8 D_8007DB78[];
extern u8 D_80030630[];
extern u8 D_80030610[];
extern u8 D_80075F20[];
extern u8 D_80075B14[];
extern u8 D_80075F80[];
extern u8 D_80075F68[];
extern u8 D_80075F58[];
extern u8 D_8004EC20[];
extern u8 D_80074C48[];
extern u8 D_8004E050[];
extern u8 D_8005901C[];
extern u8 D_80046380[];
extern u8 D_8007DC10[];
extern u8 D_8007DC30[];
extern s32 D_8007E03C;
extern s32 D_8007E050;
extern s32 D_8007E064;
extern f32 D_8004DF10;
extern void *func_8021E320(s32);
extern s32 func_801049E4(void *, s32);
extern void func_80116EB0(void *, void *);
extern void func_80116D80(void *, s32 *, s32);
extern u32 func_802D9EC4(s32);
extern void func_802295C0(s32, s32);
void func_802D85E8(s32 arg0)
{
  u8 *p;
  s32 sp1C;
  s32 n;
  s32 i;
  void *buf;
  s32 r;
  s32 a;
  s32 v;
  D_80075F20[0] = D_80074BB3;
  buf = func_8021E320(0x4900);
  *((s32 *) buf) = 0x11;
  p = ((u8 *) buf) + 4;
  for (i = 0; i < 0x1E; i++)
  {
    p[i >> 3] = p[i >> 3];
  }

  for (i = 0; i < 0x10; i++)
  {
 do { p[7 + i] = D_80030610[(i * 2) + 1]; } while (0);
  }

  for (i = 6; i < 0x30; i++)
  {
    D_80075F20[i] = D_80075F20[i];
  }

  for (i = 0; i < 0x20; i++)
  {
      { long long phantom_wide = arg0; }
    D_80075B14[i] = D_80075B14[i];
  }

  for (i = 0x4900; i < 0x800; i++)
  {
    D_80075F80[i * 10] = D_80075F80[i * 10];
  }

  func_801049E4(buf, 0x48D3);
  func_80116EB0(D_8005901C, D_80046380);
  func_80116D80(D_8007DC30, &sp1C, 1);
  r = func_802D9EC4(sp1C);
  switch ((u32) r)
  {
    case 2:
      a = D_8007E03C;
      break;

    case 3:
      a = D_8007E050;
      break;

    default:
      a = *((s32 *) 0x8007E060);
      break;

    case 4:
      a = D_8007E064;
      break;

  }

  func_802295C0(arg0, a);
}
