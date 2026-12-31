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

void *alloc_zeroed_block(M2C_UNK, M2C_UNK, M2C_UNK);

typedef struct { s32 state; f32 timeLeft; } EffectTimerData;
/**
 * Lazily allocates the effect node's private timer data (8 bytes,
 * stored at node+0x20): stage counter 0 and a countdown initialised
 * from the constant at 0x217D0C. update_effect_nodes calls this when
 * the node's timer slot is still NULL; update_timed_debris_burst_effect then counts
 * timeLeft down by gEffectDelta.
 */
void allocate_effect_timer(void *node) {
    EffectTimerData *timer;

    timer = alloc_zeroed_block(8, 2, 0);
    M2C_FIELD(node, EffectTimerData **, 0x20) = timer;
    if (timer != NULL) {
        timer->state = 0;
        timer->timeLeft = *(f32 *)0x217D0C;
    }
}
