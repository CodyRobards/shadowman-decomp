s16 *mem_block_alloc_zeroed(s32, s32, s32);
s32 unpack_archive_entry_sync(s32, void *, s32, s32 *);
s32 asset_length(s32, s32);
s32 free_texture_heap_slots_for_owner(void *);
s32 purge_flagged_texture_entries(void);
s32 sweep_texture_slots(s32);
void *alloc_zeroed_memory(s32);
s32 dispatch_objects_by_type_id(s32, void *);
s32 apply_stream_flag_bytes_to_objects(s32, s32, s32);
void debug_trace_stub(s32 *, s32, s32);
extern s32 D_20DC40;
extern s32 gEntryUnpackReplyQueue;
/**
 * Loads a level object file (magic 'Ersc', version '01') into memory and, for each of its objectCount
 * records, copies the record's inline s16 array (length at +0x26, terminated by -1) into its own
 * allocation stored at the record's first word, then registers the record with dispatch_objects_by_type_id
 * (entity-handler lookup by the id at +0x20). Returns 1 on success, 0 for a missing/invalid file;
 * called by load_level.
 */
s32 load_level_object_records(s32 archive, s32 fileId)
{
  int objectCount;
  s32 i;
  s32 j;
  u16 *cursor;
  s16 *extractedData;
  u8 *objectRecord;
  void *fileBase;
  if (fileId == (-1)) goto fail;
  if (archive == 0) return 0;
  purge_flagged_texture_entries();
  sweep_texture_slots(0);
  cursor = alloc_zeroed_memory(asset_length(archive, fileId));
  unpack_archive_entry_sync(fileId, cursor, archive, &gEntryUnpackReplyQueue);
  fileBase = cursor;
  if ((s16)cursor[0] != 0x4572) goto fail;
  if ((s16)cursor[1] != 0x7363) return 0;
  {
    s32 version = ((s16 *)cursor)[2];
    cursor += 3;
    if (version == 0x3031) goto valid;
  }
fail:
  return 0;
valid:
  objectCount = (s16)*cursor++;
  for (i = 0; i < objectCount; i++)
  {
    if ((i & 4) != 0)
      debug_trace_stub(&D_20DC40, i, objectCount);
    objectRecord = (u8 *)cursor - 4;
    cursor = (u16 *)((u8 *)cursor + 0x24);
    if (*(s16 *)(objectRecord + 0x26) != 0)
    {
      extractedData = mem_block_alloc_zeroed((*(s16 *)(objectRecord + 0x26) + 1) * 2, 2, 0);
      *(s16 **)objectRecord = extractedData;
      for (j = 0; j < *(s16 *)(objectRecord + 0x26); j++)
        *extractedData++ = *cursor++;
      *extractedData = -1;
      if ((*(u16 *)(objectRecord + 0x26) & 1) != 0)
        cursor++;
    }
    else
    {
      *(u16 **)objectRecord = 0;
    }
    dispatch_objects_by_type_id(1, objectRecord);
  }
  free_texture_heap_slots_for_owner(fileBase);
  apply_stream_flag_bytes_to_objects(archive, fileId, (u8 *)cursor - (u8 *)fileBase);
  sweep_texture_slots(1);
  return 1;
}


