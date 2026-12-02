#define sp18 (*(s32 *)(sp + 0x18))
#define sp68 (*(f32 *)(sp + 0x68))
#define sp70 (*(f32 *)(sp + 0x70))
#define sp78 (*(u16 *)(sp + 0x78))
s32 func_8010D6D8();
s32 *func_8010D6F8();
s32 func_8010EA2C();
volatile unsigned long func_80113AD0();
s32 func_8023A0DC();
extern char D_8003489C[];
extern char D_800348E0[];
extern char D_80034924[];
extern char D_80034974[];
extern char D_80034A58[];
extern char D_80034A90[];
extern char D_80034AC8[];
extern char D_80034B00[];
extern char D_80075598[];
s32 *func_8028702C(void *arg0)
{
  u8 sp[160];
  s32 *ret;
  s32 r;
  u8 *p;
  s32 total;
  s32 roll;
  u8 kind;
  sp78 = 0;
  if ((*(((u8 *) arg0) + 1)) == 0)
  {
    return (s32 *) D_80034A90;
  }
  kind = func_8010EA2C(); p = *((u8 **) (((u8 *) arg0) + 0x120));
  total = (p[0] + p[1]) + p[2]; roll = func_80113AD0() % total;
  if (((u32) roll) < p[0])
  {
    switch (kind)
    {
      case 0:
        func_8010D6D8(&sp18, D_8003489C, &sp78);
        func_8010D6D8(&sp18, D_800348E0, &sp78);
        func_8010D6D8(&sp18, D_80034924, &sp78);
        break;

      case 1:
        func_8023A0DC(0, 0, arg0, 0x3f800000, &sp68, D_80075598 + 4);
        if (((sp68 * ((f32 *) arg0)[1]) + (sp70 * ((f32 *) arg0)[3])) > (0.0f - 1))
      {
        r = func_80113AD0();
        if ((r & 7) == kind)
        {
          func_8010D6D8(&sp18, D_80034A90, &sp78);
        }
        else
        {
          func_8010D6D8(&sp18, D_80034B00, &sp78);
        }
      }
      else
      {
        func_8010D6D8(&sp18, D_80034A90, &sp78);
      }
        func_8010D6D8(&sp18, D_80034974, &sp78);
        break;

    }

  }
  else
    if (((u32) roll) < ((u32) (p[0] + p[1])))
  {
    switch (kind)
    {
      case 0:
        func_8010D6D8(&sp18, D_80034A58, &sp78);
        break;

      case 1:
        func_8010D6D8(&sp18, D_80034974, &sp78);
        break;

    }

  }
  else
    if (((u32) roll) < ((u32) ((p[0] + p[1]) + p[2])))
  {
    func_8010D6D8(&sp18, D_80034AC8, &sp78);
  }
  ret = func_8010D6F8(arg0, &sp18, sp78);
  if (ret == 0)
  {
    ret = (s32 *) D_80034B00;
  }
  return ret;
}

