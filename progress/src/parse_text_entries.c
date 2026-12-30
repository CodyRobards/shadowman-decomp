/* One source of parseable text: the blob pointer at +4 (the word at +0)
 * is unused here. Selected by index, e.g. from a script node. */
typedef struct
{
    s32 unk0;
    u8 *text;
} TextSource;
/* One parsed text entry (0x18 bytes in gTextEntries): the first 0xC bytes
 * are filled by sscanf from the record header, then the type record this
 * entry belongs to, its text, and that text's length up to the CR. */
typedef struct
{
    u8 header[0xC];
    void *typeRecord;
    u8 *text;
    s32 textLength;
} TextEntry;
/* Object type record (0x14 bytes in gObjectTypeTable): id letter at +0x10. */
typedef struct
{
    u8 pad0[0x10];
    u8 id;
    u8 pad11[3];
} ObjectTypeRecord;
s32 text_delimiter_code(u8);
u8 uppercase_ascii(u8);
void sscanf(u8 *, void *, void *);
u8 find_object_type_by_id(u8);
extern u8 gTextScanFormat[];
extern ObjectTypeRecord gObjectTypeTable[];
extern TextSource gTextSources[];
extern TextEntry gTextEntries[];
inline static int inline_fn(int arg0, int arg1, u8 arg2)
{
  return ((arg0 * 10) - arg1) + arg2;
}

/**
 * Parse the text blob named by sourceIndex into gTextEntries. Each record
 * carries a two-digit entry number at offset 5 and a type letter at
 * offset 7: sscanf fills the entry header, the text after the header
 * whitespace (up to the CR that ends the record) is stored with its
 * length, and the entry is linked to the object type record for the
 * upper-cased letter. Parsing stops at a '<' record marker or the end
 * of the blob.
 */
void parse_text_entries(s32 sourceIndex)
{
  u8 *cursor;
  u8 typeIndex;
  s32 entryIndex;
  u8 typeChar;
  cursor = gTextSources[sourceIndex].text;
  do
  {
    if (cursor != 0)
    {
      while ((*cursor) != '<')
      {
        typeChar = cursor[5];
        entryIndex = inline_fn(typeChar - '0', '0', cursor[6]);
        typeChar = cursor[7];
        sscanf(cursor, gTextScanFormat, &gTextEntries[entryIndex]);
        while (text_delimiter_code(*cursor) == 0)
        {
          cursor++;
        }

        while (((text_delimiter_code(*cursor) != 0) && ((*cursor) != 0xD)) && ((*cursor) != 0))
        {
          cursor++;
        }

        typeIndex = find_object_type_by_id(uppercase_ascii(typeChar));
        gTextEntries[entryIndex].text = cursor;
        gTextEntries[entryIndex].textLength = 0;
        while (((*cursor) != 0xD) && ((*cursor) != 0))
        {
          gTextEntries[entryIndex].textLength++;
          cursor++;
        }

        gTextEntries[entryIndex].typeRecord = &gObjectTypeTable[typeIndex];
        while (text_delimiter_code(*cursor) != 0)
        {
          cursor++;
        }

      }

    }
  }
  while (0);
}
