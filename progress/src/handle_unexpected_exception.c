u64 osGetTime(void);
u64 __udivdi3_dummy(void);
void reload_boot_code_and_restart(void);
void resume_thread(ThreadControlBlock *);
extern u8 exceptionRestartEntry[];
extern s32 gUnexpectedExceptionCount;
extern u32 gLastUnexpectedExceptionTick;

/**
 * Handler for an unexpected CPU exception in a thread (called by
 * handle_tlb_page_fault for non-TLB-refill causes).
 * Counts exceptions occurring in a burst: the counter resets when more
 * than 3,000,000 ticks (osGetTime() * 64 / 3000) have passed since the
 * previous one, and increments otherwise. Thread 1 alone is restarted
 * in place -- its entry point is reset to exceptionRestartEntry, its
 * saved-context words are cleared, the burst count is saved into it,
 * and it is resumed. Any other thread falls through to
 * reload_boot_code_and_restart(), which reboots the game.
 */
void handle_unexpected_exception(ThreadControlBlock *thread) {
    u32 currentTick;

    currentTick = osGetTime() * 64 / 3000;
    if (currentTick - gLastUnexpectedExceptionTick > 3000000) {
        gUnexpectedExceptionCount = 0;
    } else {
        gUnexpectedExceptionCount++;
    }
    if (thread->id == 1) {
        thread->entryPoint = exceptionRestartEntry;
        thread->field120 = 0;
        thread->field12C = 0;
        thread->state = 2;
        thread->field38 = gUnexpectedExceptionCount;
        gLastUnexpectedExceptionTick = osGetTime() * 64 / 3000;
        resume_thread(thread);
    } else {
        reload_boot_code_and_restart();
    }
}
