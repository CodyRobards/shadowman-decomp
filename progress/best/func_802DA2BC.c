extern int D_8007E03C;
extern int D_8007E038;
extern int D_8007E050;
extern int D_8007E048;
extern int D_8007DC10;
extern signed char D_8007DC14;
extern int D_8007E04C;
extern volatile unsigned int D_8007E026;
extern unsigned int D_8007E030;
extern volatile unsigned int D_8007E018;
typedef void *OSMesg;
typedef struct OSMesgQueue_s OSMesgQueue;
s32 func_80116D80(OSMesgQueue *, OSMesg *, s32);
s32 func_80116EB0(OSMesgQueue *, OSMesg, s32);
s32 func_80229470();
s32 func_802D9EC4();
s32 func_802DA5CC();
s32 func_802DA6E0();
extern char D_80046380[];
extern char D_8004638C;
extern char D_8005901C[];
extern void *D_8007DB68;
extern s8 D_8007DC29;
extern char D_8007DC30[];
extern s32 jtbl_2D7078;
extern s32 jtbl_2D7090;
s32 func_802DA2BC(void *arg0)
{
  s32 sp10;
  s32 temp_v0;
  s32 temp_v0_3;
  u16 temp_v0_4;
  u32 temp_v1;
  u32 temp_v1_2;
  s32 *temp;
  temp_v0 = (*((s32 *) (((char *) D_8007DB68) + 8))) + 0x3E8;
  D_8007E038 = temp_v0;
  D_8007E03C = temp_v0;
  D_8007E050 = (s32) ((*((s32 *) (((char *) D_8007DB68) + 8))) + 0x528);
  D_8007E048 = (s32) ((*((s32 *) (((char *) D_8007DB68) + 8))) + 0x488);
  D_8007E04C = (s32) ((*((s32 *) (((char *) D_8007DB68) + 8))) + 0x4B0);
  D_8007DC10 = 0;
  D_8007DC14 = 0;
  func_80116EB0((OSMesgQueue *) D_8005901C, (OSMesg) (&D_8007E038), 1);
  func_80116D80((OSMesgQueue *) D_8007DC30, (OSMesg *) (&sp10), 1);
  temp_v0 = func_802D9EC4(sp10);
  D_8004638C = 0;
  temp_v1_2 = temp_v0 - 2;
  if (temp_v1_2 < 6U)
  {
    temp = (s32 *) ((temp_v1_2 * 4) + (&jtbl_2D7078));
    return *temp;
  }
  func_802DA5CC(0);
  D_8007DC29 = 0;
  do
  {
    temp_v0_3 = func_802DA6E0();
    temp_v1 = temp_v0_3 - 2;
  }
  while (temp_v0_3 == 1);
  if (temp_v1 < 6U)
  {
    return *((s32 *) ((temp_v1 * 4) + (&jtbl_2D7090)));
  }
  if ((D_8007E026 == 0) || (((u32) D_8007E030) < 0x4900U))
  {
    if (D_8007E018 == 0)
    {
      func_80229470((*((s32 *) (((char *) D_8007DB68) + 8))) + 0x410);
      temp_v0_4 = *((u16 *) (((char *) arg0) + 0x34));
      *((u16 *) (((char *) arg0) + 0x34)) = (u16) (temp_v0_4 + 1);
      *((s32 *) (((char *) arg0) + (((s32) (temp_v0_4 << 0x10)) >> 0xE))) = *((s32 *) (((char *) D_8007DB68) + 4));
    }
  }
  D_8007DC29 = 1;
  return 1;
}

