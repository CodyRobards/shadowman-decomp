typedef struct
{
  void *task;
  s32 frameBuffer;
  void *doneQueue;
  s32 padC;
  s32 field10;
} Ent;
extern s32 gFrameBuffers[];
extern u8 gRspTasks[];
extern s32 gFrameBufferIndex;
extern u8 gRspTaskQueue[];
extern u8 gRspTaskEntries[];
extern u8 gRspTaskDoneQueue[];
void osWritebackDCacheAll(void *, s32 *);
void send_message(void *, void *, s32);
inline static u8 *inline_fn(u8 *arg0)
{
  return arg0 + (gFrameBufferIndex * 0x14);
}

/**
 * Submits the current frame's RSP task: fills this frame buffer's queue
 * entry (task pointer, frame buffer address, completion queue and the
 * 0x13 tag), writes the entry back from cache, posts it to the RSP task
 * queue and advances to the other frame buffer. Called from the main
 * loop after finish_frame_rsp_task() has built the display list.
 */
void submit_frame_rsp_task(void)
{
  Ent *entry = (Ent *) inline_fn(gRspTaskEntries);
  s32 *frameBufferSlot = &gFrameBuffers[gFrameBufferIndex];
  entry->task = (void *) (gRspTasks + (gFrameBufferIndex << 6));
  entry->doneQueue = gRspTaskDoneQueue;
  entry->frameBuffer = *frameBufferSlot;
  entry->field10 = 0x13;
  do { osWritebackDCacheAll(entry, frameBufferSlot); } while (0);
  send_message(gRspTaskQueue, gRspTaskEntries + (gFrameBufferIndex * 0x14), 1);
  gFrameBufferIndex = (gFrameBufferIndex + 1) % 2;
}
