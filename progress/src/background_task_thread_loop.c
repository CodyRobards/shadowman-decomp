typedef void *OSMesg;
typedef struct 
{
  void *mtqueue;
  void *fullqueue;
  s32 validCount;
  s32 first;
  s32 msgCount;
  OSMesg *msg;
} OSMesgQueue;
extern void osCreateMesgQueue(OSMesgQueue *, OSMesg *, s32);
extern s32 receive_message(OSMesgQueue *, OSMesg *, s32);
extern volatile unsigned char gBackgroundTaskPending;
extern OSMesgQueue gBackgroundTaskQueue;
extern OSMesg gBackgroundTaskQueueBuffer;

/**
 * Background thread main loop, called through a table. It creates the one-slot
 * background task queue, then forever receives a 16-byte task message and runs
 * the (function, argument) pairs it carries: first the pair at +0/+4, then the
 * pair at +8/+0xC (skipped when its function word is null, as when
 * post_background_task is given only one task). After the second pair it
 * clears gBackgroundTaskPending.
 */
void background_task_thread_loop(void)
{
  OSMesg taskMessage;
  void (*taskFunction)(s32);
  osCreateMesgQueue(&gBackgroundTaskQueue, &gBackgroundTaskQueueBuffer, 1);
  for (;;)
  {
    receive_message(&gBackgroundTaskQueue, &taskMessage, 1);
    taskFunction = *((void (**)(s32)) taskMessage);
    if (taskFunction)
    {
      taskFunction(*((s32 *) (((char *) taskMessage) + 4)));
    }
 do { taskFunction = *((void (**)(s32)) (((char *) taskMessage) + 8)); if (taskFunction) { taskFunction(*((s32 *) (((char *) taskMessage) + 0xC))); } gBackgroundTaskPending = 0; } while (0);
  }

}
