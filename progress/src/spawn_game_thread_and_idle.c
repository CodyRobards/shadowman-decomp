void create_thread(void *, int, int, int);
void set_thread_priority(int, int);
extern int D_103210;

/**
 * Main thread (id 0) entry: spawns thread 1 running init_game_and_run_main_loop (entry addressed as
 * 0x00103210) with a 0x800-word stack at priority 0x74, resets its own priority, then idles forever
 * while the game runs on thread 1.
 */
void spawn_game_thread_and_idle(void) {
    create_thread(&D_103210, 0x800, 0x74, 1);
    set_thread_priority(0, 0);
    while (1) {
    }
}

