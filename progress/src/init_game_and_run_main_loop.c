void func_80115EA0(s32);
void apply_vi_mode(void *);
s32 osViBlack(s32);
void init_sp_task_queue_and_thread(void);
void init_secondary_thread(void);
void init_tlb_page_manager(void);
void start_unpack_thread_and_alloc_buffers(void);
void init_audio_system(void);
void init_texture_heap(void);
void init_block_heap(void);
void open_texture_bank_stream(void);
void game_main_loop(s32);
extern char gBootViMode;
void init_game_and_run_main_loop(s32 bootArg) {
    func_80115EA0(0xFE);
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
