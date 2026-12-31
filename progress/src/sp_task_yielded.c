/* adapted from similar verified C in osSpTaskYielded in PENNY RACERS (matched), with its names changed by decompdecomp */
/* identical to sp_task_yielded in V-RALLY-PAL (local match library) (matched), with its names changed by decompdecomp */
u32 read_sp_status_register();

/**
 * Libultra-style SP-task yield check. Reads the SP status register: bit 8
 * is the yielded indication and is returned. If bit 7 (task done) is also
 * set, the task's flags word at +4 is updated in place: bit 0 takes the
 * yielded value and bit 1 is cleared. The caller only requeues the task
 * when this returns non-zero.
 */
s32 sp_task_yielded(void *task)
{
  s32 yielded;
  u32 spStatus;
  spStatus = read_sp_status_register();
  yielded = spStatus >> 8;
  yielded = yielded & 1;
  if (spStatus & 0x80)
  {
    *((s32 *) (((s8 *) task) + 4)) = (s32) (((*((s32 *) (((s8 *) task) + 4))) | yielded) & (~2));
  }
  return yielded;
}
