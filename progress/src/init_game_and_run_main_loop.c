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

M2C_UNK start_unpack_thread_and_alloc_buffers();                            /* extern */
M2C_UNK init_sp_task_queue_and_thread();                            /* extern */
M2C_UNK init_secondary_thread();                            /* extern */
M2C_UNK init_tlb_page_manager();                            /* extern */
M2C_UNK init_audio_system();                            /* extern */
M2C_UNK init_os_device_manager(M2C_UNK);                     /* extern */
M2C_UNK apply_vi_mode(M2C_UNK *);                   /* extern */
M2C_UNK game_main_loop(s32);                         /* extern */
M2C_UNK open_texture_bank_stream();                            /* extern */
M2C_UNK init_texture_heap();                            /* extern */
M2C_UNK init_block_heap();                            /* extern */
M2C_UNK osViBlack(M2C_UNK);                         /* extern */
extern M2C_UNK gBootViMode;

void init_game_and_run_main_loop(s32 arg0) {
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
    game_main_loop(arg0);
}

