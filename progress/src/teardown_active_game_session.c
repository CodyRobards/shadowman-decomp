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

s32 receive_reply_is_zero(s32 replyQueue);
void send_channel_stop_message(void);
void wait_for_pending_model_loads(void);
s32 reset_zone_and_object_counts_and_stage_from_flags(void);
void restore_heap_block_lists(void);
extern s32 gSaveMenuState;

/**
 * Tears down the active game session before a reset or level transition: syncs with the background
 * thread over the gSaveMenuState reply queue, stops the channel-control loop, waits for pending model
 * loads, resets zone/object counts and stage from the story flags, and restores the heap block lists.
 */
void teardown_active_game_session(void) {
    receive_reply_is_zero((s32)(uintptr_t)&gSaveMenuState);
    send_channel_stop_message();
    wait_for_pending_model_loads();
    reset_zone_and_object_counts_and_stage_from_flags();
    restore_heap_block_lists();
}
