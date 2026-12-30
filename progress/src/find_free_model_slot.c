typedef struct
{
  u8 pad0[0x14];
  s32 f14;
  s32 f18;
  s32 f1C;
  s32 f20;
  s32 f24;
  s32 f28;
  u8 pad2C[0x12];
  u8 state;
} Model86;
typedef struct
{
  u8 pad0[0x10];
  s32 f10;
  u8 pad14[8];
  s16 f1C;
} Dest86;
typedef struct
{
  u8 pad0[0x1C];
  s8 index;
  u8 pad1D[3];
  Model86 *model;
  Dest86 *dest;
} ModelEntry86;
typedef struct
{
  u8 pad0[0x71];
  s8 activeEntry;
} Camera86;
extern s32 gActiveModelId;
extern s32 gHighestModelEntryIndex;
extern volatile s32 gModelSlot;
extern volatile s32 gNextModelSlot;
extern Camera86 gCamera;
extern ModelEntry86 *gModelEntries;

/**
 * Finds the model slot index to load a model into (used by mode 1 of
 * set_active_model, which then fills the model fields from the slot
 * tables using this index). The default choice is the other model slot
 * (gModelSlot ^ 1). It prefers an entry whose model finished loading
 * (state 1): that entry's model and destination fields are cleared, its
 * slot index is made current, and it is returned. Otherwise it takes
 * the first unused entry that is not the camera's current entry (or,
 * when the camera has none, not the active model), clearing and
 * returning it the same way. gHighestModelEntryIndex is the highest entry index.
 */
s32 find_free_model_slot(void)
{
  s32 entryIndex;
  gNextModelSlot = gModelSlot ^ 1;
  for (entryIndex = 0; entryIndex <= gHighestModelEntryIndex; entryIndex++)
  {
    if ((gModelEntries[entryIndex].model != 0) && (gModelEntries[entryIndex].model->state == 1))
    {
      s32 slotIndex = gModelEntries[entryIndex].index;
      (*(Model86 *volatile *)&gModelEntries[entryIndex].model)->f18 = 0;
      gModelEntries[entryIndex].model->f14 = 0;
      gModelEntries[entryIndex].model->f1C = 0;
      gModelEntries[entryIndex].model->f20 = 0;
      gModelEntries[entryIndex].model->f24 = 0;
      gModelEntries[entryIndex].model->f28 = 0;
      gModelEntries[entryIndex].dest->f10 = 0;
      gModelEntries[entryIndex].dest->f1C = 0;
      gNextModelSlot = slotIndex;
      gModelEntries[entryIndex].model->state = 0;
      gModelEntries[entryIndex].index = -1;
      gModelSlot = gNextModelSlot;
      return gNextModelSlot;
    }
  }

  if (gCamera.activeEntry != (-1))
  {
    s32 camEntryIndex;
    {
      {
        {
          {
            for (camEntryIndex = 0; camEntryIndex <= gHighestModelEntryIndex; camEntryIndex++)
            {
              if (((gModelEntries[camEntryIndex].model != 0) && ((-1) != gModelEntries[camEntryIndex].index)) && (gCamera.activeEntry != camEntryIndex))
              {
                s32 slotIndex = gModelEntries[camEntryIndex].index;
                (*(Model86 *volatile *)&gModelEntries[camEntryIndex].model)->f18 = 0;
                gModelEntries[camEntryIndex].model->f14 = 0;
                gModelEntries[camEntryIndex].model->f1C = 0;
                gModelEntries[camEntryIndex].model->f20 = 0;
                gModelEntries[camEntryIndex].model->f24 = 0;
                gModelEntries[camEntryIndex].model->f28 = 0;
                gModelEntries[camEntryIndex].dest->f10 = 0;
                gModelEntries[camEntryIndex].dest->f1C = 0;
                gNextModelSlot = slotIndex;
                gModelEntries[camEntryIndex].model->state = 0;
                gModelEntries[camEntryIndex].index = -1;
                gModelSlot = gNextModelSlot;
                return gNextModelSlot;
              }
            }

          }
        }
      }
    }
  }
  else
  {
    for (entryIndex = 0; entryIndex <= gHighestModelEntryIndex; entryIndex++)
    {
      if (((gModelEntries[entryIndex].model != 0) && (gModelEntries[entryIndex].index != (-1))) && (gActiveModelId != entryIndex))
      {
        s32 slotIndex = gModelEntries[entryIndex].index;
        gModelEntries[entryIndex].model->f18 = 0;
        gModelEntries[entryIndex].model->f14 = 0;
        gModelEntries[entryIndex].model->f1C = 0;
        gModelEntries[entryIndex].model->f20 = 0;
        gModelEntries[entryIndex].model->f24 = 0;
        gModelEntries[entryIndex].model->f28 = 0;
        gModelEntries[entryIndex].dest->f10 = 0;
        gModelEntries[entryIndex].dest->f1C = 0;
        gNextModelSlot = slotIndex;
        gModelEntries[entryIndex].model->state = 0;
        gModelEntries[entryIndex].index = -1;
        gModelSlot = gNextModelSlot;
        return gNextModelSlot;
      }
    }

  }
  gModelSlot = gNextModelSlot;
  for (entryIndex = 0; entryIndex <= gHighestModelEntryIndex; entryIndex++)
  {
  }

  return gNextModelSlot;
}
