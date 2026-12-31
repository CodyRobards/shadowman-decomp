extern u8 D_8000031C[];
extern u8 gEffectState[];
extern u8 gMenuEntries[];
extern u8 entryStats[];
extern u16 gActionButtonPresets[][15];
extern u16 gActionButtonMap[];
extern u8 gEntryTotals[];
extern u8 D_80075B14[];
extern u8 gSpawnRecordTable[];
extern u8 gCollectedEntryFlags[];
extern u8 gSlotActorSaveRecord[];
extern u8 gAreaEntrySlotIds[];
extern u8 gRemainingInstanceCounts[];
extern u8 D_8004E050[];
extern s32 D_80075B10;
extern s32 D_80072D10;
extern s32 D_80072CAC;
extern s8 D_8004DF48;
extern s32 D_8007E068;
extern int D_8007E06C;
extern s32 D_8007E070;
extern f32 gAudioVolumes[2];
extern u32 compute_checksum(u8 *, u32);
extern void report_result(void *, s32);
extern void *memcpy(void *, const void *, unsigned int);
/**
 * Validates a saved-game image and applies it to live game state: after checking the trailing checksum
 * and the 0x11 version stamp, it restores option flags, audio volumes, the action-button layout,
 * unlock-flag bits, slot stats and the item tables from the image, then reports success or the
 * checksum/version failure via report_result on the task that requested the load. Counterpart of
 * save_game_data.
 */
void load_game_data(void *task, u8 *saveImage)
{
  u8 header[7];
  u32 checksum;
  u8 bits;
  u8 *flagsRecord;
  u8 *slotRecord;
  u8 *itemRecord;
  u8 *settings;
  u8 *systemData;
  u16 *actionMap;
  s32 i;
  u32 j;
  s32 status;
  f32 volumeA;
  f32 volumeB;
  memcpy(&checksum, saveImage + 0x48D3, 4);
  if (checksum != compute_checksum(saveImage, 0x48D3))
  {
    status = D_8007E06C;
    goto notify;
  }
  {
    s32 version = *((s32 *) saveImage);
    saveImage += 4;
    if (version != 0x11)
    {
      status = D_8007E070;
      goto notify;
    }
  }
  memcpy(header, saveImage, 7);
  saveImage += 7;
  i = 0;
  flagsRecord = gMenuEntries;
  systemData = D_8000031C;
  settings = gEffectState;
  actionMap = gActionButtonMap;
  *((s16 *) (systemData + 8)) = header[0];
  D_80075B10 = header[1];
  bits = header[2];
  settings[0xC] = bits >> 7;
  settings[0xD] = (bits >> 6) & 1;
  systemData[0xA] = header[6];
  volumeA = header[3] * 0.01f;
  volumeB = header[4] * 0.01f;
  memcpy(actionMap, gActionButtonPresets[systemData[0xA]], 30);
  gAudioVolumes[0] = volumeA;
  gAudioVolumes[1] = volumeB;
  do
  {
    flagsRecord[(i * 32) + 3] &= 7;
    if ((saveImage[i / 8] >> (i % 8)) & 1)
    {
      flagsRecord[(i * 32) + 3] |= 8;
    }
    else
    {
      flagsRecord[(i * 32) + 3] |= 0;
    }
    i++;
  }
  while (i < 0x1E);
  saveImage += 4;
  memcpy(gAreaEntrySlotIds, saveImage, 12);
  saveImage += 12;
  memcpy(gRemainingInstanceCounts, saveImage, 3);
  saveImage += 3;
  i = 0;
  slotRecord = entryStats;
  do
  {
    slotRecord[1] = *saveImage;
    saveImage++;
    i++;
    do
    {
      slotRecord += 2;
    }
    while (0);
  }
  while (((u32) i) < 0x10);
  memcpy(gEntryTotals, saveImage, 0x34);
  saveImage += 0x34;
  memcpy(D_80075B14, saveImage, 0x28);
  saveImage += 0x28;
  i = 0;
  itemRecord = gSpawnRecordTable;
  do
  {
    memcpy(itemRecord, saveImage, 9);
    saveImage += 9;
    i++;
    itemRecord += 10;
  }
  while (i < 0x800);
  memcpy(gCollectedEntryFlags, saveImage, 0x11);
  saveImage += 0x11;
  memcpy(gSlotActorSaveRecord, saveImage, 0x10);
  memcpy(D_8004E050, saveImage + 0x10, 8);
  D_8004DF48 = 1;
  D_80072D10 = 0;
  do
  {
    status = D_8007E068;
  }
  while (0);
  D_80072CAC = 0;
  if (status != 0)
  {
    notify:
    report_result(task, status);

  }
}

