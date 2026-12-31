typedef struct {
  u32 file_size;
  u32 game_code;
  u16 company_code;
  char ext_name[4];
  char game_name[16];
} PState;
typedef struct {
  s32 name[6];
  PState state;
  u16 pages;
  u8 isEmpty;
  u8 isShadowmanSave;
} PEntry;
typedef struct {
  u8 queue[0x20];
  PEntry entries[16];
  s32 mode;
  u8 pad3E4[4];
  u8 shadowmanSaveCount;
  u8 unk3E9;
  u8 nextSaveNameChar;
  u8 index;
  u8 pad3EC[0xA];
  u16 emptySlotCount;
  u16 occupiedSlotCount;
  u16 totalOccupiedPages;
  s16 pakSizePages;
  u16 unk3FE;
  s32 pakSizeResult;
} PMgr;
typedef struct {
  s32 type;
  u8 unk4;
  u8 slotIndex;
  u8 pad6[0xA];
  void *resultBuffer;
  void *headerBuffer;
} PReq;
extern PMgr gSaveMenuState;
extern PReq gSaveRequest;
extern u8 D_80046380[];
extern u8 gSineToggleQueue[];
extern s32 D_2D70A8[];
s32 receive_message(void *, void *, s32);
s32 send_message(void *, void *, s32);
void set_mem(void *, s32, s32);
s32 map_save_reply(s32);
void build_save_entry_name(void *, void *);
u8 find_unused_save_name_char(void);

/**
 * Advances the save-Pak scan state machine one step per call. It receives the reply to the pending Pak
 * request, maps it to a scan result, and depending on mode kicks off reading the next slot header,
 * records an empty or occupied slot (building its display name and, for Shadowman saves, flagging it),
 * or finishes the scan by recording the Pak's page total and the next unused save suffix letter.
 * Returns 1 while more work is pending, the mapped error code on failure, and 0 once the scan is
 * complete.
 */
s32 step_save_pak_scan(void)
{
  s32 replyMessage;
  s32 mappedReply;
  PEntry *entryOffset;
  PEntry *entryOffsetTimes15;
  PEntry *emptyEntry;
  PEntry *entry;

  receive_message(&gSaveMenuState, &replyMessage, 1);
  mappedReply = map_save_reply(replyMessage);
  switch ((u32) gSaveMenuState.mode)
  {
    case 0:
      if (mappedReply != 0)
        return mappedReply;
      gSaveMenuState.mode = 1;
      gSaveRequest.type = 1;
      gSaveRequest.slotIndex = gSaveMenuState.index;
      gSaveRequest.headerBuffer = &gSaveMenuState.entries[gSaveMenuState.index].state;
      send_message(gSineToggleQueue, D_80046380, 1);
      return 1;
    case 1:
      if (mappedReply == 6)
      {
        entryOffset = (PEntry *) (gSaveMenuState.index << 4);
        entryOffsetTimes15 = (PEntry *) ((u32) entryOffset - gSaveMenuState.index);
        emptyEntry = (PEntry *) ((u32) gSaveMenuState.entries + ((u32) entryOffsetTimes15 << 2));
        set_mem(emptyEntry, 0, sizeof(PEntry));
        __builtin_memcpy(emptyEntry->name, D_2D70A8, 6);
        emptyEntry->isShadowmanSave = 0;
        emptyEntry->pages = 0;
        emptyEntry->isEmpty = 1;
        gSaveMenuState.emptySlotCount++;
      }
      else if (mappedReply == 0)
      {
        entry = &gSaveMenuState.entries[gSaveMenuState.index];
        build_save_entry_name(&entry->state, entry);
        entry->isEmpty = 0;
        entry->isShadowmanSave = 0;
        entry->pages = (u32) (entry->state.file_size + 0xFF) >> 8;
        gSaveMenuState.totalOccupiedPages += *(volatile u16 *)&entry->pages;
        gSaveMenuState.occupiedSlotCount++;
        if (entry->state.company_code == 0x3531 && entry->state.game_code == 0x4E534445)
        {
          entry->isShadowmanSave = 1;
          gSaveMenuState.shadowmanSaveCount++;
        }
      }
      else
        return mappedReply;
      gSaveMenuState.index++;
      gSaveRequest.slotIndex = gSaveMenuState.index;
      gSaveRequest.headerBuffer = &gSaveMenuState.entries[gSaveMenuState.index].state;
      if (gSaveMenuState.index >= 16)
      {
        gSaveMenuState.mode = 2;
        gSaveRequest.type = 2;
        gSaveRequest.resultBuffer = &gSaveMenuState.pakSizeResult;
      }
      send_message(gSineToggleQueue, D_80046380, 1);
      return 1;
    case 2:
      if (mappedReply != 0)
        return mappedReply;
      gSaveMenuState.mode = 3;
      gSaveMenuState.pakSizePages = gSaveMenuState.pakSizeResult / 256;
      gSaveMenuState.nextSaveNameChar = find_unused_save_name_char();
    case 3:
      return 0;
    default:
      return 1;
  }
}
