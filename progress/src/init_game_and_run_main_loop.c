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

void start_unpack_thread_and_alloc_buffers(void);
void init_sp_task_queue_and_thread(void);
void init_secondary_thread(void);
void init_tlb_page_manager(void);
void init_audio_system(void);
void init_os_device_manager(s32);
void apply_vi_mode(void *);
void game_main_loop(s32);
void open_texture_bank_stream(void);
void init_texture_heap(void);
void init_block_heap(void);
void osViBlack(s32);
extern char gBootViMode;

/**
 * Boot entry, run before the game starts (its incoming argument is passed
 * on unused to game_main_loop). Brings up the OS devices (0xFE), applies
 * the boot VI mode and blanks the display, creates the SP task queue and
 * secondary threads, initialises the TLB page manager, starts the archive
 * unpack thread and allocations, initialises audio, texture and block
 * heaps, opens the texture bank stream, and finally enters game_main_loop,
 * which never returns.
 */
void init_game_and_run_main_loop(s32 bootArg) {
    init_os_device_manager(0xFE);
    apply_vi_mode(&gBootViMode);
    osViBlack(1);
    init_sp_task_queue_and_thread();
    init_secondary_thread();
    init_tlb_page_manager();
    start_unpack_thread_and_alloc_buffers();
    init_audio_system();
    init_texture_heap();
    init_block_heap();
    open_texture_bank_stream();
    game_main_loop(bootArg);
}
