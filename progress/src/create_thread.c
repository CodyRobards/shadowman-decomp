extern char D_8004CA38[];
s32 mem_block_alloc_zeroed();
s32 init_thread_control_block();
s32 resume_thread();

/**
 * Creates and starts a thread: allocates a zeroed 0x230-byte thread control block and a stack of
 * stackSizeWords*8 bytes, initializes the control block (entry point, id, priority, stack top),
 * resumes it, and returns the control block. The audio thread (id 0xA, priority 0x7A) instead uses the
 * static stack buffer at D_8004CA38 rather than allocating one.
 */
s32 create_thread(s32 entryPoint, s32 stackSizeWords, s32 priority, s32 threadId)
{
  s32 controlBlock;
  s32 stackBase;

  controlBlock = mem_block_alloc_zeroed(0x230, 3, 0);
  if (threadId == 0xA && priority == 0x7A) {
    stackBase = (s32) D_8004CA38;
  } else {
    stackBase = mem_block_alloc_zeroed(stackSizeWords * 8, 3, 0);
  }
  init_thread_control_block(controlBlock, threadId, entryPoint, 0, stackBase + stackSizeWords * 8, priority);
  resume_thread(controlBlock);
  return controlBlock;
}
