typedef struct 
{
  u8 pad0[0x14];
  s32 unk14;
  s32 unk18;
  s32 unk1C;
  s32 unk20;
  s32 unk24;
  s32 unk28;
  u8 pad2C[0x12];
  u8 unk3E;
} A;
typedef struct 
{
  u8 pad0[0x10];
  s32 unk10;
  u8 pad14[8];
  s16 unk1C;
} B;
typedef struct 
{
  u8 pad0[0x1C];
  s8 unk1C;
  u8 pad1D[3];
  A *a;
  B *b;
} E;
typedef struct 
{
  u8 pad0[0x71];
  s8 unk71;
} G;
extern s32 gActiveModelId;
extern s32 D_8005E9D4;
extern volatile s32 gModelSlot;
extern volatile s32 D_800458D4;
extern G gCamera;
extern E *gModelEntries;
s32 func_802D0868(void)
{
  s32 i;
  D_800458D4 = gModelSlot ^ 1;
  for (i = 0; i <= D_8005E9D4; i++)
  {
    if ((gModelEntries[i].a != 0) && (gModelEntries[i].a->unk3E == 1))
    {
      s32 v = gModelEntries[i].unk1C;
      (*(A *volatile *)&gModelEntries[i].a)->unk18 = 0;
      gModelEntries[i].a->unk14 = 0;
      gModelEntries[i].a->unk1C = 0;
      gModelEntries[i].a->unk20 = 0;
      gModelEntries[i].a->unk24 = 0;
      gModelEntries[i].a->unk28 = 0;
      gModelEntries[i].b->unk10 = 0;
      gModelEntries[i].b->unk1C = 0;
      D_800458D4 = v;
      gModelEntries[i].a->unk3E = 0;
      gModelEntries[i].unk1C = -1;
      gModelSlot = D_800458D4;
      return D_800458D4;
    }
  }

  if (gCamera.unk71 != (-1))
  {
    s32 i_arm;
    {
      {
        {
          {
            for (i_arm = 0; i_arm <= D_8005E9D4; i_arm++)
            {
              if (((gModelEntries[i_arm].a != 0) && ((-1) != gModelEntries[i_arm].unk1C)) && (gCamera.unk71 != i_arm))
              {
                s32 v = gModelEntries[i_arm].unk1C;
                (*(A *volatile *)&gModelEntries[i_arm].a)->unk18 = 0;
                gModelEntries[i_arm].a->unk14 = 0;
                gModelEntries[i_arm].a->unk1C = 0;
                gModelEntries[i_arm].a->unk20 = 0;
                gModelEntries[i_arm].a->unk24 = 0;
                gModelEntries[i_arm].a->unk28 = 0;
                gModelEntries[i_arm].b->unk10 = 0;
                gModelEntries[i_arm].b->unk1C = 0;
                D_800458D4 = v;
                gModelEntries[i_arm].a->unk3E = 0;
                gModelEntries[i_arm].unk1C = -1;
                gModelSlot = D_800458D4;
                return D_800458D4;
              }
            }

          }
        }
      }
    }
  }
  else
  {
    for (i = 0; i <= D_8005E9D4; i++)
    {
      if (((gModelEntries[i].a != 0) && (gModelEntries[i].unk1C != (-1))) && (gActiveModelId != i))
      {
        s32 v = gModelEntries[i].unk1C;
        gModelEntries[i].a->unk18 = 0;
        gModelEntries[i].a->unk14 = 0;
        gModelEntries[i].a->unk1C = 0;
        gModelEntries[i].a->unk20 = 0;
        gModelEntries[i].a->unk24 = 0;
        gModelEntries[i].a->unk28 = 0;
        gModelEntries[i].b->unk10 = 0;
        gModelEntries[i].b->unk1C = 0;
        D_800458D4 = v;
        gModelEntries[i].a->unk3E = 0;
        gModelEntries[i].unk1C = -1;
        gModelSlot = D_800458D4;
        return D_800458D4;
      }
    }

  }
  gModelSlot = D_800458D4;
  for (i = 0; i <= D_8005E9D4; i++)
  {
  }

  return D_800458D4;
}


