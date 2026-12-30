typedef struct 
{
  u8 text[43];
} Str43;
typedef struct 
{
  u8 pad[0x10];
  s32 effectCodeIndex;
} Row20;
typedef struct 
{
  s32 *cond;
  s32 flag;
  u8 code[2];
  u8 pad[2];
} Ent12;
s16 resolve_name_id(u8 *name, s8 *table);
s32 task_is_active(s32 id);
void set_flag(s32 flag);
s32 flag_is_set(s32 flag);
s32 flag_list_met(s32 *cond);
extern Ent12 gEffectTriggers[];
extern s8 gEffectNameTable[];
extern Str43 gEffectNameTemplate;
extern Row20 D_21A15C[];
extern s32 gEffectTableIndex;
extern s32 gEffectTriggerDone;
extern u8 *gEffectCodeList[];
extern s32 gEffectCodeIndex;
extern s16 gAssetId;
extern u8 gEffectNameBuf[];
extern u8 gEffectState[];
/**
 * Picks the effect to spawn next and resolves its name to an asset id.
 *
 * Rebuilds gEffectNameBuf from gEffectNameTemplate, patches the two
 * characters that follow its '0' with a variant code - the current level
 * entry's default, the next entry of the cycling gEffectCodeList, or the
 * first gEffectTriggers entry whose condition list holds - then stores the
 * id resolve_name_id() finds in gEffectNameTable into gAssetId.
 * On the first call after a level loads it also syncs the derived progress
 * flags: the 0xC/0xD/0xE tier from itself, and 0x13/0x14/0x15 from how many
 * of tasks 0x10/0x11/0x1C are still active.
 * Returns 1 when an effect was chosen, 0 when none was.
 */
s32 select_next_effect(void)
{
  u8 *name;
  Ent12 *trigger;
  s32 codeIndex = 0;
  s32 activeTasks;
  s32 i;
s32 __repair_result_a;
s32 __repair_phase_a;
  
  *((Str43 *) gEffectNameBuf) = gEffectNameTemplate;
  name = gEffectNameBuf;
  while ((*name) != '0')
  {
    name++;
  }

  if ((u32)(gEffectState[0x8C] - 4) < 2U)
  {
    codeIndex = D_21A15C[gEffectTableIndex].effectCodeIndex;
    name[2] = gEffectCodeList[codeIndex][0];
    name[3] = gEffectCodeList[codeIndex][1];
    gAssetId = resolve_name_id(gEffectNameBuf, gEffectNameTable);
    return 1;
  }
  else
    if (gEffectState[0x8D] == 0)
  {
    name[2] = gEffectCodeList[gEffectCodeIndex][0];
    name[3] = gEffectCodeList[gEffectCodeIndex][1];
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
    activeTasks = ((__repair_phase_a & 0xFF) + (__repair_result_a & 0xFF)) + (task_is_active(0x1C) & 0xFF);
    if (activeTasks > 0)
    {
      set_flag(0x13);
    }
    if (activeTasks >= 2)
    {
      set_flag(0x14);
    }
    if (activeTasks >= 3)
    {
      set_flag(0x15);
    }
    i = codeIndex;
    while (gEffectTriggers[i].cond != 0)
    {
      trigger = &gEffectTriggers[i];
      if (flag_list_met(trigger->cond) != 0)
      {
        if (trigger->flag != 0)
        {
          set_flag(trigger->flag);
        }
        {
          u8 first = trigger->code[0];
          u8 second = trigger->code[1];
          name[2] = first;
          name[3] = second;
        }
        gAssetId = resolve_name_id(gEffectNameBuf, gEffectNameTable);
        return 1;
      }
      i++;
    }

    gAssetId = resolve_name_id(gEffectNameBuf, gEffectNameTable);
    return 0;
  }
  gAssetId = resolve_name_id(gEffectNameBuf, gEffectNameTable);
  return 1;
}
