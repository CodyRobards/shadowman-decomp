s32 unpack_archive_entry_sync(s16, s32, s32, s32 *);
s32 asset_length(s32, s16);
s32 alloc_zeroed_memory(s32);
extern s32 gEntryUnpackReplyQueue;
extern s32 D_800596A0;
extern s32 gMenuSpriteEnterCallback;
extern s32 D_800596A8;
inline static int scaled_offset(s32 index, int bias, s32 addend)
{
  return addend + ((index << 5) - bias);
}

inline static int add_offset(s32 baseOffset, s32 offset)
{
  return baseOffset + offset;
}

#define WORD(p, o) (*(s32 *)((s8 *)(p) + (o)))
#define RELOC(p, o) { s32 v = WORD(p, o); if (v != 0) { WORD(p, o) = add_offset((s32) assetBase, v); } }
#define TABLE(p, o) { s32 v = WORD(p, o); if (v != 0) { WORD(p, o) = WORD((v * 4) + WORD(relocBases, 4), -4); } }

/**
 * Load asset `assetId` (variant `assetIndex`; -1 or a zero id loads
 * nothing) into a fresh zeroed buffer sized by asset_length(), then walk
 * the header's entry table (count at +0, 0x28-byte entries from +0xC) and
 * its linked node lists, turning each stored nonzero offset into a real
 * pointer: by adding the buffer base, by indexing the caller's tables in
 * `relocBases` (+0/+4/+8), or by the scaled-offset form. Three of the
 * relocBases fields (+8/+0xC/+0x10) are also copied into the globals
 * D_800596A8/A4/A0 for later users. Returns the relocated header in the
 * buffer, or NULL for an invalid asset id/index.
 */
void *load_and_fixup_asset(s32 assetId, s16 assetIndex, void *relocBases)
{
  s32 entryIndex;
  s32 headerOffset;
  s32 wordIndex;
  s32 relocFieldC;
  s32 relocField10;
  s32 relocField8;
  s8 *assetBase;
  s8 *header;
  s8 *entry;
  s8 *node;
  s8 *wordPtr;
  if ((assetId == 0) || (assetIndex == (-1)))
  {
    return NULL;
  }
  assetBase = (s8 *) alloc_zeroed_memory(asset_length(assetId, assetIndex));
  unpack_archive_entry_sync(assetIndex, (s32) assetBase, assetId, &gEntryUnpackReplyQueue);
  header = assetBase;
  entry = header + 0xC;
  relocFieldC = WORD(relocBases, 0xC);
  relocField10 = WORD(relocBases, 0x10);
  relocField8 = WORD(relocBases, 8);
  WORD(header, 8) = (s32) entry;
  gMenuSpriteEnterCallback = relocFieldC;
  headerOffset = WORD(header, 4);
  D_800596A0 = relocField10;
  D_800596A8 = relocField8;
  if (headerOffset != 0)
  {
    WORD(header, 4) = add_offset((s32) header, headerOffset);
  }
  entryIndex = 0;
  if (WORD(header, 0) > 0)
  {
    do
    {
      RELOC(entry, 0);
      RELOC(entry, 4);
      RELOC(entry, 8);
      RELOC(entry, 0xC);
      TABLE(entry, 0x18);
      TABLE(entry, 0x1C);
      {
        s32 v = WORD(entry, 0x20);
        if (v != 0) {
          WORD(entry, 0x20) = WORD(add_offset(v * 4, WORD(relocBases, 4)), -4);
        }
      }
      TABLE(entry, 0x24);
      node = (s8 *) WORD(entry, 0);
      wordIndex = 0;
      if (node != NULL)
      {
        do
        {
          wordPtr = node;
          do
          {
            s32 v = WORD(wordPtr, 0);
            wordIndex += 1;
            if (v != 0)
            {
              WORD(wordPtr, 0) = ((s32) assetBase) + v;
            }
            wordPtr += 4;
          }
          while (wordIndex < 6);
          RELOC(node, 0x24);
          node = (s8 *) WORD(node, 0x24);
          wordIndex = 0;
        }
        while (node != NULL);
      }
      node = (s8 *) WORD(entry, 4);
      wordIndex = 0;
      if (node != NULL)
      {
        do
        {
          wordPtr = node;
          do
          {
            s32 v = WORD(wordPtr, 0);
            do {
              wordIndex += 1;
              if (v != 0)
              {
                WORD(wordPtr, 0) = ((s32) assetBase) + v;
              }
            } while (0);
            wordPtr += 4;
          }
          while (wordIndex < 6);
          {
            s32 v = WORD(node, 0x28);
            if (v != 0) {
              WORD(node, 0x28) = scaled_offset(v, 0x20, WORD(relocBases, 0));
            }
          }
          TABLE(node, 0x2C);
          {
            s32 v = WORD(node, 0x30);
            if (v != 0) {
              WORD(node, 0x30) = ((s32) assetBase) + v;
            }
          }
          {
            s32 v = WORD(node, 0x34);
            if (v != 0) {
              WORD(node, 0x34) = ((s32) assetBase) + v;
            }
          }
          RELOC(node, 0x38);
          node = (s8 *) WORD(node, 0x34);
          wordIndex = 0;
        }
        while (node != NULL);
      }
      {
        s8 *q = (s8 *) WORD(entry, 0xC);
        if (q != NULL)
        {
          do
          {
            s32 v = WORD(q, 0xC);
            if (v != 0)
            {
              WORD(q, 0xC) = add_offset(WORD(relocBases, 8), (v * 0x18) - 0x18);
            }
            {
              s32 w = WORD(q, 0x10);
              if (w != 0)
              {
                WORD(q, 0x10) = ((s32) assetBase) + w;
              }
            }
            q = (s8 *) WORD(q, 0x10);
          }
          while (q != NULL);
        }
      }
      entryIndex += 1;
      entry += 0x28;
    }
    while (entryIndex < WORD(header, 0));
  }
  return header;
}
