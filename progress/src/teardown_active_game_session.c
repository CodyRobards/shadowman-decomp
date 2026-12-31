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

M2C_UNK restore_heap_block_lists();                            /* extern */
M2C_UNK send_channel_stop_message();                            /* extern */
M2C_UNK receive_reply_is_zero(M2C_UNK *);                   /* extern */
M2C_UNK reset_zone_and_object_counts_and_stage_from_flags();                            /* extern */
M2C_UNK wait_for_pending_model_loads();                            /* extern */
extern M2C_UNK gSaveMenuState;

void teardown_active_game_session(void) {
    receive_reply_is_zero(&gSaveMenuState);
    send_channel_stop_message();
    wait_for_pending_model_loads();
    reset_zone_and_object_counts_and_stage_from_flags();
    restore_heap_block_lists();
}

