extern u8 D_8000031C[];
extern u8 D_80000325;
extern u8 D_80075B13;
extern u8 D_80074BB3;
extern u8 gEffectState[];
extern u8 gMenuEntries[];
extern u8 entryStats[];
extern u8 gEntryTotals[];
extern u8 D_80075B14[];
extern u8 gSpawnRecordTable[];
extern u8 gCollectedEntryFlags[];
extern u8 gSlotActorSaveRecord[];
extern u8 gAreaEntrySlotIds[];
extern u8 gRemainingInstanceCounts[];
extern u8 D_8004E050[];
extern u8 gSineToggleQueue[];
extern u8 D_80046380[];
extern u8 gSaveMenuState[];
extern s32 D_8007E03C;
extern s32 D_8007E050;
extern s32 D_8007E060;
extern s32 D_8007E064;
extern f32 gAudioVolumes[2];
extern u8 *alloc_buffer(s32);
extern u32 compute_checksum(u8 *, u32);
extern s32 send_message(void *, void *, s32);
extern s32 receive_message(void *, s32 *, s32);
extern u32 map_save_reply(s32);
extern s32 report_result(s32, s32);
extern void *memcpy(void *, const void *, unsigned int);
typedef struct 
{
  s32 command;
  u8 pad04[2];
  s16 flag;
  s32 size;
  s32 offset;
  u8 pad10[4];
  u8 *buffer;
} SaveRequest;
extern SaveRequest gSaveRequest;
typedef union 
{
  u8 bytes[7];
  struct 
  {
    u32 : 16;
    u32 enabledA : 1;
    u32 enabledB : 1;
    u32 : 14;
  } bits;
} SaveHeader;
inline static u32 save_byte_from_float(f32 value, f32 limit)
{
  if (!(limit <= value))
  {
    return (s32) value;
  }
  return ((s32) (value - limit)) | 0x80000000U;
}

inline static u32 inline_fn(u32 arg0)
{
  return arg0;
}

/**
 * Builds the whole save-game image and writes it to the save service.
 *
 * Assembles a 0x4900-byte block in a freshly allocated buffer: a 7-byte header
 * (build id, option flags and two clamped float settings), a 30-bit unpacking of
 * the unlock flags, the slot/collectible/effect records, then a byte-sum checksum
 * over the first 0x48D3 bytes. The block is queued as gSaveRequest command 6, the
 * reply message is mapped to a result category, and that status code is handed to
 * report_result on the task object that initiated the save.
 */
void save_game_data(s32 task)
{
  SaveHeader header;
  volatile unsigned int checksum;
  volatile unsigned int replyCode;
  u8 *saveBuffer;
  u8 *cursor;
  u32 j;
  s32 index;
  s32 status;
  u32 byte;
  gEntryTotals[0] = D_80074BB3;
  saveBuffer = alloc_buffer(0x4900);
  cursor = saveBuffer + 4;
  *((s32 *) saveBuffer) = 0x11;
  header.bytes[0] = D_80000325;
  header.bytes[1] = D_80075B13;
  {
    u8 *settings = gEffectState;
    header.bits.enabledA = settings[0xC] != 0;
    header.bits.enabledB = settings[0xD] != 0;
  }
  byte = inline_fn(save_byte_from_float(gAudioVolumes[0] * (*((f32 *) 0x2D6DA0)), *((f32 *) 0x2D6DA4)));
  header.bytes[3] = byte;
  {
    f32 value = gAudioVolumes[1] * *(f32 *)0x2D6DA8;
    f32 limit = *(f32 *)0x2D6DAC;
    if (!(limit <= value)) {
      byte = (s32)value;
    } else {
      byte = (s32)(value - limit);
      byte |= 0x80000000U;
    }
  }
  header.bytes[4] = byte;
  header.bytes[5] = D_8000031C[7];
  header.bytes[6] = D_8000031C[0xA];
  memcpy(cursor, header.bytes, 7);
  cursor += 7;
  {
    u8 *flagsRecord = gMenuEntries;
    index = 0;
    do
    {
      if (0x38 & flagsRecord[(index * 32) + 3])
      {
        cursor[index / 8] |= 1 << (index % 8);
      }
      else
      {
        cursor[index / 8] &= ~(1 << (index % 8));
      }
      index++;
    }
    while (index < 0x1E);
  }
  cursor += 4;
  memcpy(cursor, gAreaEntrySlotIds, 12);
  cursor += 12;
  memcpy(cursor, gRemainingInstanceCounts, 3);
  cursor += 3;
  {
    u8 *slotRecord = entryStats;
    index = 0;
    do
    {
      *cursor = slotRecord[(index * 2) + 1];
      index++;
      cursor++;
    }
    while (((u32) index) < 0x10);
  }
  memcpy(cursor, gEntryTotals, 0x34);
  cursor += 0x34;
  memcpy(cursor, D_80075B14, 0x28);
  cursor += 0x28;
  index = 0;
  do
  {
    memcpy(cursor, ((char *) gSpawnRecordTable) + (index * 10), 9);
    cursor = cursor + 9;
    index++;
  }
  while (index < 0x800);
  memcpy(cursor, gCollectedEntryFlags, 0x11);
  cursor += 0x11;
  memcpy(cursor, gSlotActorSaveRecord, 0x10);
  memcpy(cursor + 0x10, D_8004E050, 8);
  checksum = compute_checksum(saveBuffer, 0x48D3);
  memcpy(saveBuffer + 0x48D3, &checksum, 4);
  gSaveRequest.command = 6;
  gSaveRequest.flag = 1;
  gSaveRequest.offset = 0;
  gSaveRequest.size = 0x4900;
  gSaveRequest.buffer = saveBuffer;
  send_message(gSineToggleQueue, D_80046380, 1);
  receive_message(gSaveMenuState, &replyCode, 1);
  switch (map_save_reply(replyCode))
  {
    case 2:
      status = D_8007E03C;
      break;

    case 3:
      status = D_8007E050;
      break;

    case 4:
      status = D_8007E064;
      break;

    default:
      status = D_8007E060;
      break;

  }

  report_result(task, status);
}
