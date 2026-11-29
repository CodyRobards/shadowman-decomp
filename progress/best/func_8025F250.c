extern void func_80246F50();
extern void func_802C074C(s32, s32, s32);
extern void func_8026B618(s32, s32);
extern void func_80268E6C(s32, s32);
extern void func_8023DF7C(void *, void *, s32, s32, s32, s32);
extern s32 D_25D6EC;
extern s32 D_25EB34;
extern s32 D_25FB40;
extern s8 D_8002C1BC;
extern s32 D_8002D424;
extern s32 D_8002DBD0;
extern s32 D_800309F0;
extern s32 D_80030C74;
extern s32 D_80031114;
extern s32 D_80044E84;
extern s16 D_80044E9A;
extern s32 *D_80052778;
extern u8 D_80074C37;
extern u8 D_80074C38;
extern u8 D_80074C39;
extern s32 *D_80074C44;
extern s32 D_800752D0;
extern s32 D_800753E4;
extern s32 D_80075518;
extern s32 D_80075568;
extern s8 D_80075F22;
extern s32 D_8007DB78;
typedef struct 
{
  u8 pad[2];
  u8 flag;
  u8 rest[25];
} Ent;
void func_8025F250(void)
{
  s32 **var_v1;
  s32 temp;
  u8 *temp2;
  s8 *temp3;
  temp = D_8002D424 & 4;
  if (temp)
  {
    if (D_80074C37 != 0)
    {
      D_80074C37 -= 1;
      D_80074C39 -= 1;
    }
    else
    {
      D_80074C37 = 3;
      D_80074C39 += 3;
    }
  }
  else
    if (D_8002D424 & 8)
  {
    if (D_80074C37 < 3U)
    {
      D_80074C37 += 1;
      D_80074C39 += 1;
    }
    else
    {
      D_80074C37 = 0;
      D_80074C39 -= 3;
    }
  }
  if (D_8002D424 & 1)
  {
    if (D_80074C38 != 0)
    {
      D_80074C38 -= 1;
      D_80074C39 -= 4;
    }
    else
    {
      D_80074C38 = 4;
      D_80074C39 += 0x10;
    }
  }
  else
    if (D_8002D424 & 2)
  {
    if (D_80074C38 < 4U)
    {
      D_80074C38 += 1;
      D_80074C39 += 4;
    }
    else
    {
      D_80074C38 = 0;
      D_80074C39 -= 0x10;
    }
  }
  if (D_8002D424 & 0x700)
  {
    if (D_80074C39 < 0x11U)
    {
      if (((Ent *) (&D_800309F0))[D_80074C39].flag != 0)
      {
        s32 *__base_D_25D6EC;
        D_80031114 = D_80074C39;
        temp2 = (u8 *) (&D_8002DBD0);
        D_80044E84 = *((s32 *) (temp2 + 4));
        *((s32 *) (((u8 *) (&D_80044E84)) + 4)) = *((s32 *) (((u8 *) (&D_8002DBD0)) - -0x14));
        func_80246F50(-1, 1, *((s32 *) (((u8 *) (&D_8002DBD0)) + 4)));
        func_802C074C(-1, 1, 0);
        func_80246F50(-1, 0);
        func_802C074C(-1, 0, 0);
        func_80246F50(0x1D, 1);
        func_802C074C(0x1D, 1, 0);
        temp3 = (s8 *) (&D_8007DB78);
        *(temp3 + 0x23) = 1;
        D_80075F22 = 0;
        func_8026B618(1, 1);
        func_8023DF7C(&D_80075568, &D_80075518, 0x87, 0xA, 0x28, 2);
        D_80030C74 = 4;
        D_800752D0 = 0;
        D_800753E4 = 0;
        D_80030C74 = 1;
        *(((s8 *) (&D_8007DB78)) + 0x20) = 1;
        D_80044E9A = 0;
        D_8002D424 = 0;
        func_80268E6C(4, -0x7530);
        __base_D_25D6EC = &D_25D6EC;
        D_80074C44 = __base_D_25D6EC;
        var_v1 = (s32 **) 0x80050000;
        D_8002C1BC = 1;
        goto block_23;
      }
    }
    else
      if (D_80074C39 == 0x13)
    {
 do { D_80074C44 = &D_25EB34; D_8002C1BC = 1; } while (0);
      var_v1 = &D_80052778;
      block_23:
      *var_v1 = &D_25FB40;

    }
  }
}
