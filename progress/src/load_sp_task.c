extern s8 D_A0000000;
void *make_physical_sp_task_copy(SpTaskLoadCopy *);
s32 sp_dma_busy(s32);
s32 sp_dma_transfer(s32, s32, void *, s32);
s32 sp_try_set_pc(s32);
s32 sp_write_status(s32);
s32 invalidate_cache_range(void *, s32);

/**
 * Loads an SP task ready for osSpTaskStartGo to run: makes a physical-address
 * copy of the 0x40-byte task (make_physical_sp_task_copy), flushes it from the
 * data cache, clears SP status bits, sets the SP PC to IMEM start while the SP
 * is halted, then DMAs the task copy into the tail of SP DMEM and the task's
 * microcode into SP IMEM, waiting for each DMA to be accepted and finish.
 * Flag bit0 makes the copy take its +0x38/+0x3C pair as the +0x18/+0x1C pair
 * (and clears bit0 in the original); with flag bit2 also set, the copy's +0x10
 * word is reloaded from the uncached word at (original +0x38) + 0xBFC.
 */
void load_sp_task(SpTaskLoadCopy *task) {
    SpTaskLoadCopy *taskCopy;

    taskCopy = (SpTaskLoadCopy *)make_physical_sp_task_copy(task);
    if (taskCopy->flags & 1) {
        taskCopy->field18 = taskCopy->field38;
        taskCopy->field1C = taskCopy->field3C;
        task->flags &= ~1;
        if (taskCopy->flags & 4) {
            taskCopy->field10 = *(volatile u32 *)(uintptr_t)((task->field38 + 0xBFC) | 0xA0000000);
        }
    }
    invalidate_cache_range(taskCopy, 0x40);
    sp_write_status(0x2B00);
    while (sp_try_set_pc(SP_IMEM_ADDR) == -1) { }
    while (sp_dma_transfer(1, SP_DMEM_TASK_ADDR, taskCopy, 0x40) == -1) { }
    while (((s32 (*)(void))sp_dma_busy)() != 0) { }
    while (sp_dma_transfer(1, SP_IMEM_ADDR, taskCopy->ucode, taskCopy->ucodeSize) == -1) { }
}
