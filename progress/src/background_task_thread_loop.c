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
extern s32 receiveMessage(OSMesgQueue *, OSMesg *, s32);
extern volatile unsigned char gBackgroundTaskPending;
extern OSMesgQueue gBackgroundTaskQueue;
extern OSMesg gBackgroundTaskQueueBuffer;
void background_task_thread_loop(void)
{
  OSMesg msg;
  void (*f)(s32);
  osCreateMesgQueue(&gBackgroundTaskQueue, &gBackgroundTaskQueueBuffer, 1);
  for (;;)
  {
    receiveMessage(&gBackgroundTaskQueue, &msg, 1);
    f = *((void (**)(s32)) msg);
    if (f)
    {
      f(*((s32 *) (((char *) msg) + 4)));
    }
 do { f = *((void (**)(s32)) (((char *) msg) + 8)); if (f) { f(*((s32 *) (((char *) msg) + 0xC))); } gBackgroundTaskPending = 0; } while (0);
  }

}

