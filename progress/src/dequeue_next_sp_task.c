s32 get_inactive_vi_framebuffer(void);
extern u32 gSpTaskState;
extern s32 gQueuedSpTaskHead;
/**
 * Picks the next SP task for the caller (start_next_sp_task) to start, writing it to *chosenTaskOut.
 * *freeSlotFlags bit 0/1 says SP slot 0/1 (gSpTaskState+0/+4) is free: a preferred type-2 task
 * (gSpTaskState+8) is taken first if slot 0 is free, otherwise the head of the queued task list
 * (gQueuedSpTaskHead) is taken when it is not owned by the current context (word at node+4 !=
 * get_inactive_vi_framebuffer()), either promptly if its flag bit 3 (8) is set and slot 0 is free, or when both
 * slots are free (also reported via *fromQueueOut so the caller clears slot 1 too). Dequeued tasks are
 * unlinked by advancing their li
 */
void dequeue_next_sp_task(s32 *freeSlotFlags, void **chosenTaskOut, void **fromQueueOut)
{
  s32 freeSlotFlagsValue = *freeSlotFlags;
  u32 *spTaskState = &gSpTaskState;
  void *preferredTask = (void *) spTaskState[2];
  void *queuedTask = (void *) spTaskState[3];
  if ((preferredTask != 0) && (freeSlotFlagsValue & 1)) {
    *chosenTaskOut = preferredTask;
    spTaskState[2] = *((u32 *) (((u8 *) preferredTask) + 0xC));
    return;
  }
  if ((queuedTask != 0) && ((*((s32 *) (((u8 *) queuedTask) + 4))) != get_inactive_vi_framebuffer())) {
    if ((*((s32 *) (((u8 *) queuedTask) + 0x10))) & 8) {
      if (freeSlotFlagsValue & 1) {
        *chosenTaskOut = queuedTask;
        *((s32 *) (((u8 *) queuedTask) + 0x10)) =
          (*((s32 *) (((u8 *) queuedTask) + 0x10))) & (~8);
        gQueuedSpTaskHead = *((s32 *) (((u8 *) queuedTask) + 0xC));
      }
    } else if (freeSlotFlagsValue == 3) {
      *fromQueueOut = queuedTask;
      *chosenTaskOut = queuedTask;
      gQueuedSpTaskHead = *((s32 *) (((u8 *) queuedTask) + 0xC));
    }
  }
}
