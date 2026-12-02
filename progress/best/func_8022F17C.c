extern u8 D_8007DC04;
extern u8 D_8007BD98;
extern s32 D_80074BB0;
extern s32 D_8004563C;
extern s32 D_8002D250;
extern s32 D_80030E54;
extern s32 D_8004AE38;
extern s32 D_80075560;
extern s32 D_800755CC;
extern s32 D_80075F20;
extern f32 D_00202194;
void func_8023B8B8(void *, s32, s32, void *, void *, s32);
s32 func_802304E0(s32);
void func_8022C730(s32, s32, s32);
void *memcpy(void *, const void *, s32);
void func_802BFBB0(void *, f32);
void func_802BFAE8(void);
inline static u8 *inline_fn(s32 *arg0)
{
  return ((u8 *) arg0) + 0x30;
}

void func_8022F17C(s32 arg0)
{
  s32 type;
  s32 n;
  s32 idx;
  s32 result;
  s32 __repair_phase_result;
  s32 *table;
  void *obj;
  if (D_8007DC04 != 5)
  {
    type = D_80074BB0;
    if ((((((type != 12) && (type != 14)) && (arg0 < 2)) && (arg0 >= 0)) && (D_8004563C < 2)) && (D_8002D250 == 0))
    {
      D_8002D250 = 1;
      if (D_8007BD98 == 0)
      {
        n = 0x84; idx = 0x17; result = 0x85;
      }
      else
      {
        n = 0x86; idx = 0x18; result = 0x87;
        type = D_80030E54 - 1;
        if (((u32) type) < 15)
        {
          switch (type)
          {
            case 0:
              idx = 0x19;
              break;

            case 1:
              idx = 0x1A;
              break;

            case 2:
              idx = 0x1B;
              break;

            case 3:
              idx = 0x1C;
              break;

            case 4:
              idx = 0x1D;
              break;

            case 5:
              idx = 0x1E;
              break;

            case 6:
              idx = 0x1F;
              break;

          }

        }
      }
      func_8023B8B8(&D_8004AE38, n, result, &D_800755CC, &D_80075560, 0x8202);
      result = func_802304E0(0x4000);
      func_8022C730(idx, result, 1);
      obj = *((void **) ((((u8 *) (&D_800755CC)) - 0x64) + 0x64));
      __repair_phase_result = func_802304E0((*((u16 *) (((u8 *) obj) + 0x3A))) << 3);
      *((s32 *) (((u8 *) (&D_80075560)) + 4)) = __repair_phase_result;
      memcpy((void *) __repair_phase_result, *((void **) (((u8 *) obj) + 0x28)), (*((u16 *) (((u8 *) obj) + 0x3A))) << 3);
      if ((*((u32 *) inline_fn(&D_80075F20))) & 4)
      {
        func_802BFBB0(*((void **) ((((u8 *) (&D_800755CC)) - 0x64) + 0x64)), 0.5f);
      }
      if ((*((u32 *) (((u8 *) (&D_80075F20)) + 0x30))) & 0x400)
      {
        func_802BFAE8();
      }
    }
  }
}

