s32 post_dma_transfer();
s32 receive_message();
s32 send_message();
s32 invalidate_dcache();
s32 invalidate_icache();
s32 osCreateMesgQueue();
extern char D_8004C680[];
extern char D_80080000[];
inline static int inline_fn(s32 *arg0, int arg1)
{
  return (*arg0) + arg1;
}

typedef struct { short field_0; unsigned char pad_2[2]; int field_4; } __repair_record_sp54;
/**
 * DMA worker thread loop: creates its own completion message queue, then forever receives DMA requests
 * from the queue at D_8004C680. When the **(request+0x18) byte is 0xFF it posts a DMA transfer (source
 * = aligned word at request+8, destination = page byte at *(request+0x10)+0xA shifted by 12 plus
 * 0x80080000), waits for completion, invalidates/writes back 0x1000 bytes of cache at the destination,
 * then marks the request field_0 = 1 and sends it back on the reply queue.
 */
void dma_request_thread_loop(void)
{
  void *dmaQueue;
  char dmaRequest[0x18];
  char dmaMesgQueue[0x18];
  s32 dmaQueueBuffer;
  void *sp54;
  void *dmaDoneMsg;
  osCreateMesgQueue(dmaMesgQueue, &dmaQueueBuffer, 1);
  dmaQueue = dmaMesgQueue;
  for (;;)
  {
    receive_message(D_8004C680, &sp54, 1);
    if ((*(*((u8 **) (((char *) sp54) + 0x18)))) == 0xFF)
    {
      do
      {
        do
        {
          post_dma_transfer(dmaRequest, 1, 0, ((__repair_record_sp54*)sp54)->field_4, ((*((u8 *) (((char *) (*((s32 **) (((char *) sp54) + 0x10)))) + 0xA))) << 0xC) + D_80080000, inline_fn((s32 *) (((char *) sp54) + 8), 1) & (~1), dmaQueue);
        }
        while (0);
      }
      while (0);
      do
      {
        receive_message(dmaQueue, &dmaDoneMsg, 1);
      }
      while (0);
      invalidate_dcache(((*((u8 *) (((char *) (*((s32 **) (((char *) sp54) + 0x10)))) + 0xA))) << 0xC) + D_80080000, 0x1000);
      invalidate_icache(((*((u8 *) (((char *) (*((s32 **) (((char *) sp54) + 0x10)))) + 0xA))) << 0xC) + D_80080000, 0x1000);
    }
    ((__repair_record_sp54*)sp54)->field_0 = 1;
    send_message(D_8004C680 - 0x1234, sp54, 1);
    continue;
    break;
  }

}


