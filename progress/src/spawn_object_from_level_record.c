s32 spawn_object(f32 *, f32 *, s32, s32, s32, s32);
s32 hash_string(s32 *);
s32 set_active_model(s32, s16, s32);
extern s32 D_20DC98;
extern s32 D_20DCA8;
extern s32 gObjectList;
extern s32 gLevelId;
extern s32 gLevelSpawnRecords;
extern s8 gAreaId;
s32 spawn_object_from_level_record(void *arg0, s32 arg1)
{
  f32 sp18[3];
  f32 sp28[3];
  unsigned short var_v0;
  if ((*((s16 *) (((char *) ((arg1 * 0x2C) + gLevelSpawnRecords)) + 4))) == (-1))
  {
    return 0;
  }
  sp18[0] = *((f32 *) (((char *) arg0) + 4));
  sp18[1] = *((f32 *) (((char *) arg0) + 8));
  sp18[2] = *((f32 *) (((char *) arg0) + 0xC));
  sp28[0] = (f32) (*((s32 *) (((char *) arg0) + 0x10)));
  sp28[1] = (f32) (*((s32 *) (((char *) arg0) + 0x14)));
  sp28[2] = 0;
  if (gAreaId == 0x17)
  {
    if ((gLevelId == 4) && ((hash_string(&D_20DC98) == (*((s32 *) (((char *) arg0) + 0x20)))) || (hash_string(&D_20DCA8) == (*((s32 *) (((char *) arg0) + 0x20))))))
    {
      return 1;
    }
    goto block_8;
  }
  block_8:
  if (set_active_model(gObjectList, *((s16 *) (((char *) arg0) + 0x24)), 1) != 0)
  {
    spawn_object(sp18, sp28, arg1 + 0x225, *((s32 *) (((char *) arg0) + 0x18)), *((s32 *) (((char *) arg0) + 0x1C)), gLevelSpawnRecords + (arg1 * 0x2C));
    return 1;
  }
}


