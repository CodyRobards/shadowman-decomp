s32 unpack_archive_entry_sync();
s32 func_80104BF0();
extern char gEntryUnpackReplyQueue[];
u32 *load_relocated_archive_entry(s32 arg0, s16 arg1, u32 *arg2) {
  u32 *s0;
  s32 i;
  s32 n;
  if (arg2 == NULL) {
    s0 = (u32 *)func_80104BF0(arg0, arg1);
  } else {
    s0 = arg2;
    unpack_archive_entry_sync(arg1, s0, arg0, gEntryUnpackReplyQueue);
  }
  n = s0[0] >> 2;
  for (i = 0; i < n; i++) {
    s0[i] += (u32)s0;
  }
  return s0;
}
