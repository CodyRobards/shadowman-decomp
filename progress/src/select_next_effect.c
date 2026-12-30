typedef struct 
{
  u8 b[43];
} Str43;
typedef struct 
{
  u8 pad[0x10];
  s32 m10;
} Row20;
typedef struct 
{
  s32 list;
  s32 code;
  u8 b8;
  u8 b9;
  u8 pad[2];
} Ent12;
s16 resolve_name_id();
s32 task_is_active();
void set_flag(s32);
s32 flag_is_set();
s32 flag_list_met();
extern Ent12 gEffectTriggers[];
extern s8 gEffectNameTable[];
extern Str43 gEffectNameTemplate;
extern Row20 D_21A15C[];
extern s32 D_800305B8;
extern s32 gEffectTriggerDone;
extern u8 *gEffectCodeList[];
extern s32 gEffectCodeIndex;
extern s16 gAssetId;
extern u8 gEffectNameBuf[];
extern u8 gEffectState[];
s32 select_next_effect(void)
{
  u8 *s2;
  Ent12 *e;
  s32 idx = (unsigned int) 0;
  s32 sum;
  s32 a;
s32 __repair_result_a;
s32 __repair_phase_a;
  
  *((Str43 *) gEffectNameBuf) = gEffectNameTemplate;
  s2 = gEffectNameBuf;
  while ((*s2) != '0')
  {
    s2++;
  }

  if ((u32)(gEffectState[0x8C] - 4) < 2U)
  {
    idx = D_21A15C[D_800305B8].m10;
    s2[2] = gEffectCodeList[idx][0];
    s2[3] = gEffectCodeList[idx][1];
    gAssetId = resolve_name_id(gEffectNameBuf, gEffectNameTable);
    return 1;
  }
  else
    if (gEffectState[0x8D] == 0)
  {
    s2[2] = gEffectCodeList[gEffectCodeIndex][0];
    s2[3] = gEffectCodeList[gEffectCodeIndex][1];
    gEffectCodeIndex++;
    if (gEffectCodeList[gEffectCodeIndex] == 0)
    {
      gEffectCodeIndex = 0;
    }
    gAssetId = resolve_name_id(gEffectNameBuf, gEffectNameTable);
    return 1;
  }
  else
  {
    if (gEffectTriggerDone != 0)
    {
      return 0;
    }
    gEffectTriggerDone = 1;
    if (flag_is_set(0xE) != 0)
    {
      set_flag(0xC);
      set_flag(0xD);
    }
    else
      if (flag_is_set(0xD) != 0)
    {
      set_flag(0xC);
    }
    __repair_phase_a = task_is_active(0x10);
    __repair_result_a = task_is_active(0x11);
    sum = ((__repair_phase_a & 0xFF) + (__repair_result_a & 0xFF)) + (task_is_active(0x1C) & 0xFF);
    if (sum > 0)
    {
      set_flag(0x13);
    }
    if (sum >= 2)
    {
      set_flag(0x14);
    }
    if (sum >= 3)
    {
      set_flag(0x15);
    }
    a = idx;
    while (gEffectTriggers[a].list != 0)
    {
      e = &gEffectTriggers[a];
      if (flag_list_met(e->list) != 0)
      {
        if (e->code != 0)
        {
          set_flag(e->code);
        }
        {
          u8 first = e->b8;
          u8 second = e->b9;
          s2[2] = first;
          s2[3] = second;
        }
        gAssetId = resolve_name_id(gEffectNameBuf, gEffectNameTable);
        return 1;
      }
      a++;
    }

    gAssetId = resolve_name_id(gEffectNameBuf, gEffectNameTable);
    return 0;
  }
  gAssetId = resolve_name_id(gEffectNameBuf, gEffectNameTable);
  return 1;
}


