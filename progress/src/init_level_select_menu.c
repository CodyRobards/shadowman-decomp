extern s32 D_25F1E8;
extern s32 menuAssetBase;
extern s8 gCurrentViewChanged;
extern s32 menuEntries;
extern s32 gMenuArchive;
extern s32 gEntryUnpackReplyQueue;
extern s32 *gCurrentView;
extern s32 gLevelId;
extern s32 menuIconPal;
extern s32 menuPreviewBase;
extern u32 menuPreviewStep;
extern s8 menuPreviewIcon;
extern s8 menuPreviewFlip;
extern s8 menuCursorCol;
extern s8 menuCursorRow;
extern u8 menuSelection;
extern s32 gEffectState;
extern s32 gSaveMenuState;
void send_channel_stop_message(void);
void receive_reply_is_zero(s32 *);
void flush_menu_backdrop_cache(void);
s32 load_relocated_archive_entry(s32 *, s32, s32);
u32 asset_length(s32 *, s32);
void unpack_archive_entry_sync(s32, s32, s32 *, s32 *);
s32 flag_is_set(s16);
inline static u8 inline_fn(u8 arg0)
{
  return arg0;
}

/**
 * Sets up the level-select menu. Cycles the backdrop slot, tells the save-menu
 * thread to initialise, points the backdrop pointer at its default (0x25F1E8)
 * and flushes the backdrop cache. It then loads the icon palette table (asset
 * 5, relocated in place at menuAssetBase + 0x12E00), zeroes the preview icon
 * and flip state, and loads the preview image (asset 0x4D) and the backdrop
 * asset (0x4C). Each of the 17 menu entries (0x1C bytes: flag id, available
 * byte, level key) is marked available when its flag is set, or when the
 * override byte at gEffectState + 0x8D is clear. Finally the selection starts
 * at the entry whose level key matches the current level (gLevelId's low byte,
 * minus 0x10 when at least 0x10; level 0x15 selects entry 0) and the cursor
 * column/row are derived from the selection index (4 entries per row).
 */
void init_level_select_menu(void)
{
  s8 *entryCursor;
  s8 *effectStateBytes;
  u32 entryIndex;
  s32 unlocked;
  struct Entry { s16 flagId; u8 available; u8 levelKey; u8 rest[24]; } *entries;
  send_channel_stop_message();
  receive_reply_is_zero(&gSaveMenuState);
  gCurrentViewChanged = 1;
  gCurrentView = &D_25F1E8;
  flush_menu_backdrop_cache();
  menuIconPal = load_relocated_archive_entry(&gMenuArchive, 5, menuAssetBase + 0x12E00);
  entryIndex = 0;
  unlocked = 1;
  menuPreviewIcon = 0;
  menuPreviewFlip = 0;
  menuPreviewStep = asset_length(&gMenuArchive, 0x4D);
  menuPreviewBase = menuIconPal + ((asset_length(&gMenuArchive, 5) >> 2) * 4);
  unpack_archive_entry_sync((entryIndex = 0, 0x4D), menuPreviewBase, &gMenuArchive, &gEntryUnpackReplyQueue);
  unpack_archive_entry_sync(0x4C, menuAssetBase, &gMenuArchive, &gEntryUnpackReplyQueue);
  effectStateBytes = (s8 *) (&gEffectState);
  entryCursor = (s8 *) (&menuEntries);
  init_entry:
  if (flag_is_set(*((s16 *) entryCursor)) != 0)
  {
    entryCursor[2] = unlocked;
  }
  else
    if ((*((u8 *) (effectStateBytes + 0x8D))) == 0)
  {
    entryCursor[2] = unlocked;
  }
  else
  {
    entryCursor[2] = 0;
  }

  next_entry:
  entryIndex++;

  entryCursor += 0x1C;
  if (entryIndex < 0x11U)
  {
    goto init_entry;
  }
  if (gLevelId != 0x15)
  {
    menuSelection = *((u8 *) (((s8 *) (&gLevelId)) + 3));
    if (menuSelection >= 0x10U)
    {
      menuSelection = (*((u8 *) (((s8 *) (&gLevelId)) + 3))) - 0x10;
    }
  }
  else
  {
    menuSelection = 0;
  }
  entries = (struct Entry *) &menuEntries;
  entryIndex = 0;
  while (1)
  {
    if (entries[entryIndex].levelKey == menuSelection)
    {
      menuSelection = entryIndex;
      break;
    }
    entryIndex++;
    if (entryIndex >= 0x11U)
    {
      break;
    }
  }

  menuCursorCol = inline_fn(menuSelection) & 3;
  menuCursorRow = (s8) (((u8) menuSelection) >> 2);
}
