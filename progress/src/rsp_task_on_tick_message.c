void send_message_to_masked_listeners(s32, s32);
void set_sp_status_0x400(void);
extern volatile s32 gFrameTickCount;
extern volatile s32 gFrameRawTickCount;
extern s32 gSpTaskState[];

/**
 * Handles message 2 of the RSP task dispatch loop (frame tick). It increments both frame counters
 * (gFrameTickCount and gFrameRawTickCount), sends message 2 to listeners whose mask includes bit 1,
 * and — when the SP task state word 2 is nonzero and the current task (gSpTaskState word 0) has type 1
 * — sets bit 4 of the task's word 4 and writes 0x400 to the SP status register.
 */
void rsp_task_on_tick_message(void)
{
  gFrameTickCount += 1;
  gFrameRawTickCount += 1;
  send_message_to_masked_listeners(1, 2);
  if (gSpTaskState[2] != 0) {
    s32 *currentTask = (s32 *)gSpTaskState[0];
    if (currentTask != NULL && *(s32 *)*currentTask == 1) {
      currentTask[4] |= 4;
      set_sp_status_0x400();
    }
  }
}

