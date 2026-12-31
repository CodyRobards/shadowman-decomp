/* machine draft (m2c) for gcc-2.7.2-kmc -G0 -mips3 -mgp32 -mfp32 -O2, tried by autopilot */
#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))
#define M2C_ERROR(desc) (0)
#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif
s32 receive_message(s32 *, s32 *, s32);
s32 send_message(s32 *, s32, s32);
s32 osCreateMesgQueue(s32 *, s32 *, s32) __attribute__((pure));
extern s32 gSiQueueInitialized;
extern s32 gSiMesgBuffer;
extern s32 data_8004F088;
extern s32 gSiMesgQueue;
/**
 * Ensures the SI message queue exists (creating it with a one-entry buffer and priming it on first
 * use), then blocks receiving a message from it, waiting for SI/PIF DMA completion. Used by controller
 * and Pak code before starting SI DMA.
 */
void init_si_queue_and_wait(void) {
 s32 *initFlag;
 s32 receivedMsg;
 initFlag=&gSiQueueInitialized;
 if ((*initFlag)==0) {
  (*initFlag)=1;
  if (0x100 & (unsigned long)initFlag) {
  } else {
  }
  osCreateMesgQueue(&data_8004F088,&gSiMesgBuffer,1);
  send_message(&gSiMesgQueue,0,0);
 }
 receive_message(&gSiMesgQueue,&receivedMsg,1);
}
