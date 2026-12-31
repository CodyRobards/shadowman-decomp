extern s32 *gHeapBlockHead;
extern s32 *gHeapBlockSecondHead;
/**
 * Walks both heap-block lists: first gHeapBlockHead to its end (result unused), then
 * gHeapBlockSecondHead (gHeapBlockHead[1]) tracking the last node. There are no stores and no known
 * direct callers, and the final conditional assignment to the local node is dead in the compiled code
 * - the walks remain as fault-checked loads exactly as in the original.
 */
void walk_heap_block_lists(void)
{
  s32 *node;
  s32 *lastNode;
  s32 nextNode;
  for (node = gHeapBlockHead; node != NULL; node = (s32 *)*node) {}
  lastNode = NULL;
  for (node = gHeapBlockSecondHead; node != NULL; node = (s32 *)*node) lastNode = node;
  if (lastNode != NULL) {
    nextNode = *lastNode;
    if ((nextNode ^ (s32)node) != (s32)lastNode) node = lastNode;
  }
}


