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

M2C_UNK clear_actor_slot(M2C_UNK);                     /* extern */
M2C_UNK call_effect_channel_handler(M2C_UNK, M2C_UNK);            /* extern */

/**
 * Sends -10000 to effect channel 4 (via call_effect_channel_handler(4, -10000)),
 * then clears actor slot 0 (clear_actor_slot(0)). No direct callers were found
 * in the game code; this entry point is reached through a pointer or table.
 */
void reset_effect_channel4_and_actor_slot0(void) {
    call_effect_channel_handler(4, -0x2710);
    clear_actor_slot(0);
}
