s32 evict_model_cache_entry();
s32 spawn_slot_actor();
s32 retire_actor();
s32 release_slot_effect_emitter();
extern volatile long gActorSlots[];
extern u16 gSlotModelEntryIds[];
extern char gEffectState[];
inline static char *inline_fn(s32 arg0, int arg1, char *arg2)
{
  return (arg0 * arg1) + arg2;
}

/**
 * Replace the actor occupying actor slot `slot` with actor `actorId`,
 * where actorId -1 clears the slot instead.
 *
 * In both cases the slot's effect channel is released first
 * (release_slot_effect_emitter), then any actor already in the slot has bit 2 of its
 * model's flags set, is retired, and the slot record (16 bytes per slot
 * in gActorSlots: actor pointer at +0, actor id at +4, active flag at
 * +8) is emptied. For a real actor, the slot's previously stored entry
 * id (gSlotModelEntryIds[slot], 0xFFFF when empty) is unloaded if present, the
 * slot is marked active with the new id, and spawn_slot_actor creates
 * the actor. When clearing, the stored entry id is unloaded and set to
 * 0xFFFF, the slot id becomes -1, and that -1 is mirrored into the
 * effect state's per-slot id (+0x30 + slot*4) and flag byte
 * (+0x2C + slot, cleared).
 *
 * The raw byte-offset pointer arithmetic below is the original form and
 * is kept unchanged: rewriting it with typed struct accesses changes
 * how this compiler addresses gActorSlots and breaks the match.
 */
void set_slot_actor(s32 actorId, s32 slot)
{
  char *effectStateBase;
  u16 *slotEntryId;
  void *slotRecord;
  void *existingActor;
  void *actorModel;
  void *slotRecordForSpawn;
  release_slot_effect_emitter(slot);
  { u8 *bp = gActorSlots; slotRecord = bp + slot * 0x10; }
  existingActor = *((void **) (((char *) slotRecord) + 0));
  if (existingActor != NULL)
  {
    actorModel = *((void **) (((char *) (*((void **) (((char *) existingActor) + 8)))) + 0x64));
    if (actorModel != NULL)
    {
      *((u16 *) (((char *) actorModel) + 0x3C)) |= 4;
    }
    retire_actor(*((void **) (((char *) slotRecord) + 0)));
    *((void **) (((char *) slotRecord) + 0)) = NULL;
    *((s32 *) (((char *) slotRecord) + 8)) = 0;
    *((s32 *) (((char *) slotRecord) + 4)) = -1;
  }
  if (actorId != (-1))
  {
    if (gSlotModelEntryIds[slot] != 0xFFFF)
    {
      evict_model_cache_entry(gSlotModelEntryIds[slot]);
    }
    { u8 *bp = gActorSlots; slotRecordForSpawn = bp + slot * 0x10; }
    *((s32 *) (((char *) slotRecordForSpawn) + 8)) = 1;
    *((s32 *) (((char *) slotRecordForSpawn) + 4)) = actorId;
    spawn_slot_actor(actorId, slot);
    return;
  }
  { u8 *bp = (u8 *) gSlotModelEntryIds; slotEntryId = (u16 *) (bp + slot * 2); }
  if ((*slotEntryId) != 0xFFFF)
  {
    if (1)
    {
      evict_model_cache_entry((*slotEntryId));
    }
  }
  *slotEntryId = 0xFFFF;
  *((s32 *) (((char *) inline_fn(slot, 0x10, gActorSlots)) + 4)) = actorId;
  effectStateBase = gEffectState;
  *((s32 *) (((char *) inline_fn(slot, 4, effectStateBase)) + 0x30)) = actorId;
  *((s8 *) (((char *) (slot + effectStateBase)) + 0x2C)) = 0;
}
