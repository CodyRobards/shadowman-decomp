extern void register_display_node(u32 *);
extern char gDisplayEntries[];
extern s32 gDisplayEntryCount;
extern s32 D_80058E10;

// One slot in the display-entry table (0x18 bytes each).
typedef struct DisplayQueueEntry {
  u8 active;
  u8 pad01[3];
  s32 data04;
  s32 data08;
  s32 data0C;
  u8 field10;
  u8 flag11;
  u8 pad12[6];
} DisplayQueueEntry;

/**
 * Queues one primitive into the next display entry (while fewer than
 * 0x180 entries are queued): registers its header node, sets that
 * header's index field (bits 16-22) if unset, stores the three data
 * words and the two flag/count bytes from the arguments, charges
 * D_80058E10 for the display commands this primitive will emit, and
 * advances the entry count. gDisplayEntryCount is the entry count/index.
 */
void queue_primitive(s32 data04, s32 data08, s32 data0C, u8 field10, u8 flagSource, u32 *headerWordPtr) {
  u32 headerWord;
  u32 headerHigh;
  u32 maskedIndexField;
  DisplayQueueEntry *entry;
  if (gDisplayEntryCount < 0x180) {
    entry = (DisplayQueueEntry *) (gDisplayEntries + gDisplayEntryCount * 0x18);
    register_display_node(headerWordPtr);
    headerWord = *headerWordPtr;
    headerHigh = headerWord >> 16;
    maskedIndexField = headerHigh & 0x7f;
    if (!(headerHigh & 1)) {
      u32 cleared = headerWord & 0xFF80FFFF;
      u32 indexField = (maskedIndexField | 1) << 16;
      s32 savedCounter = D_80058E10;
      *headerWordPtr = cleared | indexField;
      D_80058E10 = savedCounter + 8;
    }
    entry->active = 1;
    entry->data04 = data04;
    entry->data08 = data08;
    entry->data0C = data0C;
    entry->flag11 = (flagSource >> 1) & 1;
    if (data08 != 0) {
      D_80058E10 += 3;
    } else {
      if (data0C != 0) {
        D_80058E10 += 2;
      }
      D_80058E10 = D_80058E10 + (((s32) ((field10 & 0xFF) - 2) / 2) + (field10 & 1)) + 1;
      entry->field10 = field10;
    }
    gDisplayEntryCount += 1;
  }
}
