void *alloc_zeroed_block(s32, s32, s32);
s32 receive_message(s32 *, s32 *, s32);
s32 send_message(s32 *, void *, s32);
s32 osCreateMesgQueue(s32 *, s32 *, s32);
extern s32 gTlbPageManagerQueue;
inline static int inline_fn(u32 pageCount, int entrySize, s32 slotListSize, int headerSize)
{
  return (pageCount * entrySize) + (slotListSize + headerSize);
}

/* Type-3 request to the TLB page manager: allocate a page group of
 * requestedBytes and reply on replyQueue. pageGroup is a zeroed scratch
 * block (0x18-byte header, then per-page entries if the flags word at
 * +8 has bit 0 set, then the slot list) that the manager links in as
 * the group node and replies with basePage << 12. */
typedef struct { s16 type; s16 pad; s32 requestedBytes; void *pageGroup; s32 *replyQueue; } TlbAllocRequest;

/**
 * Asks the TLB page manager for a page-group buffer of requestedSize bytes
 * and returns the reply (basePage << 12), the address the caller DMAs into.
 * allocationFlags is stored at +8 in the group block the manager links in;
 * its bit 0 also decides whether the block reserves a 4-byte entry per page
 * before the slot list (callers currently pass 0).
 */
s32 request_buffer_allocation(s32 requestedSize, s32 allocationFlags)
{
  s32 replyQueue[6];
  TlbAllocRequest request;
  s32 replyBuffer[2];
  s32 slotListSize;
  u32 pageCount;
  void *pageGroup;
  pageCount = ((u32) (requestedSize + 0xFFF)) >> 0xC;
  slotListSize = (pageCount + 1) & (~1);
  if (!(allocationFlags & 1))
  {
    pageCount = 0;
  }
  osCreateMesgQueue(replyQueue, &replyBuffer[0], 1);
  request.type = 3;
  request.requestedBytes = requestedSize;
  request.replyQueue = replyQueue;
  pageGroup = alloc_zeroed_block(inline_fn(pageCount, 4, slotListSize, 0x18), 3, 0);
  request.pageGroup = pageGroup;
  *((s32 *) (((char *) pageGroup) + 8)) = allocationFlags;
  send_message(&gTlbPageManagerQueue, &request, 1);
  receive_message(replyQueue, &replyBuffer[1], 1);
  return replyBuffer[1];
}
