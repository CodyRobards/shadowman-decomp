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

M2C_UNK init_rsp_task_buffer_queue();                            /* extern */
M2C_UNK init_frame_buffers();                            /* extern */
M2C_UNK init_pad_thread();                            /* extern */
M2C_UNK start_background_task_thread();                            /* extern */
M2C_UNK start_channel_control_thread();                            /* extern */
M2C_UNK reset_button_code_sequences();                            /* extern */
M2C_UNK register_text_sources_from_asset(M2C_UNK *, M2C_UNK);          /* extern */
extern M2C_UNK gInitialView;
extern M2C_UNK gLevelArchive;
extern M2C_UNK *gCurrentView;

/**
 * Boot-time setup run by game_main_loop before the framebuffers and video mode are configured:
 * installs init_game_mode as the current view, registers the level archive's text sources (entry
 * 0xB4), starts the pad, channel-control and background-task threads, creates the RSP task buffer
 * queue and frame buffers, and resets both button-code sequences.
 */
void init_game_systems(void) {
    gCurrentView = &gInitialView;
    register_text_sources_from_asset(&gLevelArchive, 0xB4);
    init_pad_thread();
    start_channel_control_thread();
    start_background_task_thread();
    init_rsp_task_buffer_queue();
    init_frame_buffers();
    reset_button_code_sequences();
}

