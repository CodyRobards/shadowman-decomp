s32 *init_stream_reader(s32 *, s32);
void close_stream(void *);
s32 stream_seek_to(void *, u32, s32);
s32 stream_get_saved_pos(char *);
s32 queue_sound(s16, s32, s32);
s32 lowercase_string_in_place();
s16 lookup_sound_sample_id();
s16 resolve_name_id();
u32 stream_read_u32();
s32 hash_string();
extern char gSoundNameIdTable[];
extern u32 D_8002D170;
extern s32 D_8002D174;
extern char gSoundArchive[];
extern s32 gFrameRawTickCount;
extern u8 D_8007DB7A;
/**
 * Finds the named RIFF sound in the entry table, scans its chunks for the TIME value (storing it, or
 * -1 when absent, to D_8002D170 and resetting the stream counters), then plays the mapped sample
 * unless D_8007DB7A suppresses playback.
 */
void load_sound_by_name(s32 unusedArg, void *filename)
{
  s16 soundEntryId;
  s32 entryIndex;
  s32 streamReader;
  u32 chunkTag;
  u32 riffSize;
  u32 chunkSize;
  u32 timeValue;
  u8 secondChar;
  void *nameCursor;
  nameCursor = filename;
  timeValue = -1U;
  soundEntryId = resolve_name_id(nameCursor, gSoundNameIdTable);
  entryIndex = soundEntryId & 0xFFFF;
  if (entryIndex != 0xFFFF)
  {
    streamReader = init_stream_reader(gSoundArchive, entryIndex);
    if (stream_read_u32(streamReader) == 0x46464952)
    {
      riffSize = stream_read_u32(streamReader);
      stream_read_u32(streamReader);
      do
      {
        loop_3:
        if (stream_get_saved_pos(streamReader) < riffSize)
        {
          u32 timeChunkTag = 0x454D4954;
          chunkTag = stream_read_u32(streamReader);
          chunkSize = stream_read_u32(streamReader);
          if (chunkTag == timeChunkTag)
          {
            timeValue = stream_read_u32(streamReader);
          }
          else
          {
            stream_seek_to(streamReader, chunkSize, 1);
          }
          goto loop_3;
        }

      }
      while (0);
    }
    close_stream(streamReader);
    D_8002D170 = timeValue;
    D_8002D174 = 0;
    gFrameRawTickCount = 0;
    lowercase_string_in_place(nameCursor);
    if ((*((u8 *) (0 + ((char *) nameCursor)))) == 0x64)
    {
      secondChar = *((u8 *) (((char *) nameCursor) + 1));
      if ((((secondChar == 0x61) && ((*((u8 *) (((char *) nameCursor) + 2))) == 0x74)) && ((*((u8 *) (((char *) nameCursor) + 3))) == secondChar)) && ((*((u8 *) (((char *) nameCursor) + 4))) == 0x5C))
      {
        nameCursor += 5;
      }
    }
    hash_string(nameCursor);
    if (D_8007DB7A == 0)
    {
      queue_sound(lookup_sound_sample_id(soundEntryId), 0x3F, 0x7FFD);
    }
  }
}


