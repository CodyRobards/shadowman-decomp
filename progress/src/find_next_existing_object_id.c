s32 find_object_by_id(s32, s32);
extern s8 gSavedSceneObjectId;
extern s32 gHighestModelEntryIndex;
extern s32 gObjectList;
/**
 * Finds the next existing object id stepping away from the saved scene object id: upward when the
 * starting id is above it, downward otherwise, wrapping around the 0..gHighestModelEntryIndex range.
 * Returns the first id for which find_object_by_id succeeds, as a float for the menu value that called
 * it.
 */
f32 find_next_existing_object_id(f32 startingObjectId)
{
  unsigned char objectId = (s32) startingObjectId;
  s32 stepDirection = -1;
  if (((s8) objectId) > gSavedSceneObjectId)
  {
    stepDirection = 1;
  }
  while (find_object_by_id(gObjectList, (s8) objectId) == 0)
  {
    objectId += stepDirection;
    if (gHighestModelEntryIndex < ((s8) objectId))
    {
      objectId = 0;
      continue;
    }
    if (((s8) objectId) < 0)
    {
      objectId = *((u8 *) (((s8 *) (&gHighestModelEntryIndex)) + 3));
    }
  }

  return (f32) ((s8) objectId);
}


