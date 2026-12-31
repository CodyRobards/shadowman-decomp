s32 init_thread_control_block(void *, s32, s32 *, s32, void *, s32);
s32 resume_thread(void *);
s32 set_mem(s32 *, s32, s32);
s32 osCreateMesgQueue(void *, void *, s32);
extern s32 D_10635C;
extern s32 gSecondaryThreadWorkspace;

/**
 * Sets up and starts a secondary thread during boot (called by
 * init_game_and_run_main_loop after the SP task queue thread is started). Inside the
 * gSecondaryThreadWorkspace blob it: stores 0x96 at +0x4B8 and a
 * 0xDEADBEEF sentinel at +0x100 (the bottom of the new thread's stack),
 * creates a message queue at +0x338 backed by the buffer at +0x350
 * (0x5A messages), fills the first 0x100 bytes with 0xC9, initializes a
 * thread control block at +0x108 (id 0x63, entry point at 0x10635C,
 * stack at +0x100, priority 0x7D) and resumes that thread.
 */
void init_secondary_thread(void) {
    s32 *workspace = &gSecondaryThreadWorkspace;
    workspace[0x4B8 / 4] = 0x96;
    workspace[0x100 / 4] = 0xDEADBEEF;
    osCreateMesgQueue((s8 *)workspace + 0x338, (s8 *)workspace + 0x350, 0x5A);
    set_mem(workspace, 0xC9, 0x100);
    init_thread_control_block((s8 *)workspace + 0x108, 0x63, &D_10635C, 0, (s32 *)((s8 *)workspace + 0x100), 0x7D);
    resume_thread((s8 *)workspace + 0x108);
}
