s32 memBlockFree(s32);
s32 receiveMessage(s32 *, s32 *, s32);
s32 sendMessage(s32 *, void *, s32);
s32 osCreateMesgQueue(s32 *, s32 *, s32);
extern s32 gTlbPageManagerQueue;

/* Type-2 TLB page-manager message: release the page group whose base
 * address is in arg0; the manager replies on arg2's queue with the
 * group's own (now unlinked) node block. */
typedef struct {
    s16 type;
    s16 pad;
    s32 pageGroupAddress;
    s32 *replyQueue;
} TlbPageGroupReleaseRequest;

/**
 * Release a TLB page group through the page-manager thread and free its
 * node block. Creates a one-slot reply queue, sends the type-2 release
 * request for the group at pageGroupAddress (the manager frees every
 * used TLB slot page of the group and unlinks it), waits for the reply,
 * and frees the returned group node with memBlockFree. Called through a
 * table, so it has no direct callers in the ROM.
 */
void release_tlb_page_group_and_free_node(s32 pageGroupAddress)
{
  s32 replyQueue[6];
  TlbPageGroupReleaseRequest releaseRequest;
  s32 replyBuffer[2];
  osCreateMesgQueue(replyQueue, replyBuffer, 1);
  releaseRequest.type = 2;
  releaseRequest.pageGroupAddress = pageGroupAddress;
  releaseRequest.replyQueue = replyQueue;
  sendMessage(&gTlbPageManagerQueue, &releaseRequest, 1);
  receiveMessage(replyQueue, &replyBuffer[1], 1);
  memBlockFree(replyBuffer[1]);
}
