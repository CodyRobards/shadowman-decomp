s32 spawn_zone_trigger_task(s32 *);
s32 acquire_and_remember_asset_entry(s32, s16, s32 *);
extern s32 D_245E4C;
extern s32 D_2462B0;
extern s32 gZoneTriggerCount;
extern s32 gObjectRecordCount;
extern s32 gObjectRecordTable;
extern s32 gZoneTriggers;
inline static int inline_fn(s32 arg0, s16 arg1)
{
  return !acquire_and_remember_asset_entry(arg0, arg1, &D_245E4C);
}

inline static char *inline_fn2()
{
  return (char *) (&gObjectRecordTable);
}

/**
 * Acquires a level's cached event-record and object-record entries, then links zone triggers to the
 * object records referencing them: spawns a task for any trigger with no referencing object, stores
 * each trigger's referencing-object count at +8, and returns 1 (0 if an entry id is -1 or either entry
 * is unavailable). Called from load_level with the level descriptor's entry-id pairs.
 */
s32 link_zone_triggers_to_objects(s32 arg0, s16 arg1, s16 arg2)
{
  s32 i;
  s32 j;
  s32 k;
  s32 a0v;
  if ((arg1 == (-1)) || (arg2 == (-1)))
  {
    return 0;
  }
  a0v = arg0;
  if (!acquire_and_remember_asset_entry(a0v, arg1, &D_2462B0))
  {
    return 0;
  }
  if (inline_fn(a0v, arg2))
  {
    return 0;
  }
  for (i = 0; i < gZoneTriggerCount; i++)
  {
    s32 *row = (&gZoneTriggers) + (i * 23);
    k = 0;
 do { for (j = 0; j < gObjectRecordCount; j++) { if ((*((s32 *) ((inline_fn2() + (j * 0x50)) + 0x10))) == ((&gZoneTriggers) + (i * 23))) { k++; } } if (k == 0) { spawn_zone_trigger_task(row); } *((s32 *) (((char *) row) + 8)) = k; } while (0);
  }

  return 1;
}

