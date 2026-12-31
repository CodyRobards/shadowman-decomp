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

M2C_UNK alLink(s32, void *);                        /* extern */

/**
 * Libultra ALEventQueue constructor: zeroes the five queue words at offsets 0..0x10, then links
 * eventCount events (0x1C bytes apart, starting at events) into the queue with alLink. Called by
 * init_sound_player with the player's event queue, a heap buffer of maxEvents events (0x60 at boot),
 * and that count. The if/else around the identical alLink calls and the M2C_FIELD writes are
 * match-required scaffolding.
 */
void alEvtqNew(void *queue, s32 events, s32 eventCount) {
    s32 event;
    s32 index;

    index = 0;
    M2C_FIELD(queue, s32 *, 0x10) = 0;
    M2C_FIELD(queue, s32 *, 8) = 0;
    M2C_FIELD(queue, s32 *, 0xC) = 0;
    M2C_FIELD(queue, s32 *, 0) = 0;
    M2C_FIELD(queue, s32 *, 4) = 0;
    if (eventCount > 0) {
        event = events;
        do {/*__repair_call_balance*/if(index){
            alLink(event, queue);}else{
            alLink(event, queue);}/*__repair_loop_weight*/do {
            index += 1;} while (0);
            event += 0x1C;
        } while (index < eventCount);
    }
}

