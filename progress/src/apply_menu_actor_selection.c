typedef struct 
{
  s16 unk0;
  u8 pad[0x1E];
} Rec;
typedef struct 
{
  u8 pad0[8];
  s16 unk8;
  u8 padA[0x2A];
} Level;
typedef struct 
{
  u8 pad0[8];
  s16 unk8;
  s16 unkA;
} Unk75F58;
typedef struct 
{
  s32 unk0;
  s32 unk4;
  s32 unk8;
  s32 unkC;
} Unk2DBD0;
extern Rec gMenuEntries[];
extern s8 menuActorEntry[];
extern u8 gCurrentViewChanged;
extern s32 gPendingView;
extern s32 gCurrentView;
extern s32 D_8002DBD4;
extern s32 D_8002DBE4;
extern s32 D_80074C3C;
extern Unk75F58 gSlotActorSaveRecord;
extern Level gLevels[];
extern s32 gLevelId;
extern s16 gQueuedInput;
extern s32 gInputPressed;
extern Unk2DBD0 gActorSlots[];
void set_pending_other_mode_l_bit_0x40(void);
void call_effect_channel_handler(s32, s32);
void set_slot_actor(s32, s32);
void request_actor_scene(s32, s32, s32);
/**
 * Applies the menu's two actor picks to the actor slots (clearing a slot whose pick is -1), records
 * the special target actor id (7, or 0x19 when the level mode is nonzero) in D_80074C3C if either pick
 * matches, and clears queued input and slot flags.
 */
void apply_menu_actor_selection(void)
{
    s32 *__base_D_80074C3C;
    Level *__base_D_209890;
  s32 levelMode;
  set_pending_other_mode_l_bit_0x40();
  gCurrentViewChanged = 1;
  gCurrentView = gPendingView;
  call_effect_channel_handler(4, -0x7530);
  if (gMenuEntries[menuActorEntry[0]].unk0 != D_8002DBD4)
  {
    if (menuActorEntry[0] == (-1))
    {
      set_slot_actor(-1, 0);
      request_actor_scene(-1, 0, 0);
    }
    else
    {
      set_slot_actor(gMenuEntries[menuActorEntry[0]].unk0, 0);
      request_actor_scene(gMenuEntries[menuActorEntry[0]].unk0, 0, 0);
    }
  }
  if (gMenuEntries[menuActorEntry[1]].unk0 != D_8002DBE4)
  {
    if (menuActorEntry[1] == (-1))
    {
      set_slot_actor(-1, 1);
      request_actor_scene(-1, 1, 0);
    }
    else
    {
      set_slot_actor(gMenuEntries[menuActorEntry[1]].unk0, 1);
      request_actor_scene(gMenuEntries[menuActorEntry[1]].unk0, 1, 0);
    }
  }
  __base_D_80074C3C = &D_80074C3C;
  do { Unk75F58 *targetState;
  (*__base_D_80074C3C) = -1;
  targetState = &gSlotActorSaveRecord;
  __base_D_209890 = gLevels;
  levelMode = (__base_D_209890 + gLevelId)->unk8;
  targetState->unk8 = -1;
  targetState->unkA = -1;
  if (levelMode == 0)
  {
    if (gMenuEntries[menuActorEntry[0]].unk0 == 7)
    {
      (*__base_D_80074C3C) = 7;
    }
    if (gMenuEntries[menuActorEntry[1]].unk0 == 7)
    {
      (*__base_D_80074C3C) = 7;
    }
  }
  else
  {
    if (gMenuEntries[menuActorEntry[0]].unk0 == 0x19)
    {
      (*__base_D_80074C3C) = 0x19;
    }
    if (gMenuEntries[menuActorEntry[1]].unk0 == 0x19)
    {
      (*__base_D_80074C3C) = 0x19;
    }
  } } while (0);
  (*(u16 *)&gQueuedInput) = 0;
  gInputPressed = 0;
  gActorSlots[0].unkC = 0;
  gActorSlots[1].unkC = 0;
}


