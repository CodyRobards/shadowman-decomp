s32 init_stream_reader();
s32 close_stream();
s32 stream_seek_to();
s32 stream_at_end();
s8 stream_read_u8();
s32 stream_read_u32();
s32 retire_flagged_objects_in_list();
extern void *gDefaultListHead;
extern s32 gObjectListHeads;
extern s32 gHighestModelEntryIndex;
/**
 * Opens the stream for the given table/index at streamOffset and, if it is not at end and starts with
 * the "FLGS" tag, reads four flag bytes from the stream into the payload (+0x74..+0x77) of every
 * type-2 object in all per-model object lists and in the extra gDefaultListHead list, setting bit 0x20 at
 * payload+0x7E when the first byte is not -1. It then closes the stream and retires flagged type-2
 * objects (see retire_flagged_objects_in_list) from every list.
 */
void apply_stream_flag_bytes_to_objects(s32 arg0, s32 arg1, s32 arg2)
{
    volatile u64 scratch[2];
  s32 i;
  s32 *var_s1;
  s32 temp_s4;
  s32 temp_v0;
  s32 var_s2;
  s32 var_s2_2;
  void **temp_a0;
  void *temp_s0;
  void *temp_s0_2;
  void *var_s1_2;
  temp_s4 = gHighestModelEntryIndex + 1;
  temp_v0 = init_stream_reader();
  stream_seek_to(temp_v0, arg2, 0);
 do { if ((stream_at_end(temp_v0) == 0) && (stream_read_u32(temp_v0) == 0x464C4753)) { i = 0; if (i < temp_s4) { do { var_s1 = *((s32 *) ((i * 4) + gObjectListHeads)); loop_5: var_s1 = *var_s1; if (var_s1 != NULL) { if ((*((s32 *) (((char *) var_s1) + 0x18))) == 2) { temp_s0 = *((void **) (((char *) var_s1) + 8)); if (1) { *((s8 *) (((char *) temp_s0) + 0x74)) = stream_read_u8(temp_v0); *((s8 *) (((char *) temp_s0) + 0x75)) = stream_read_u8(temp_v0); *((s8 *) (((char *) temp_s0) + 0x76)) = stream_read_u8(temp_v0); } *((s8 *) (((char *) temp_s0) + 0x77)) = stream_read_u8(temp_v0); if ((*((s8 *) (((char *) temp_s0) + 0x74))) != (-1)) { *((u16 *) (((char *) temp_s0) + 0x7E)) |= 0x20; } } goto loop_5; } i += 1; } while (i < temp_s4); } var_s1_2 = gDefaultListHead; var_s1_2 = *(void **)var_s1_2; if (var_s1_2 != NULL) { do { if ((*((s32 *) (((char *) var_s1_2) + 0x18))) == 2) { temp_s0_2 = *((void **) (((char *) var_s1_2) + 8)); *((s8 *) (((char *) temp_s0_2) + 0x74)) = stream_read_u8(temp_v0); *((s8 *) (((char *) temp_s0_2) + 0x75)) = stream_read_u8(temp_v0); *((s8 *) (((char *) temp_s0_2) + 0x76)) = stream_read_u8(temp_v0); *((s8 *) (((char *) temp_s0_2) + 0x77)) = stream_read_u8(temp_v0); if ((*((s8 *) (((char *) temp_s0_2) + 0x74))) != (-1)) { *((u16 *) (((char *) temp_s0_2) + 0x7E)) |= 0x20; } } var_s1_2 = *((void **) (((char *) var_s1_2) + 0)); } while (var_s1_2 != NULL); } } } while (0);
  close_stream(temp_v0);
  i = 0;
  if (i < temp_s4)
  {
    do
    {
      temp_a0 = *((s32 *) ((i * 4) + gObjectListHeads));
      i += 1;
      retire_flagged_objects_in_list(temp_a0);
    }
    while (i < temp_s4);
  }
  retire_flagged_objects_in_list(gDefaultListHead);
}

