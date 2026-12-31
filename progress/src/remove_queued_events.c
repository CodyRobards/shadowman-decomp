/* adapted from similar verified C in _removeEvents in PENNY RACERS (matched), with its names changed by decompdecomp */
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

s32 set_interrupt_mask(s32);                             /* extern */
M2C_UNK alLink(void *, void *);              /* extern */
M2C_UNK alUnlink(void *);                      /* extern */

/**
 * Remove every timed event queued for a voice: with interrupts masked, walk the time-sorted list at
 * queue+8; for each node whose event sound (+0x10) is voice, add the node's time delta (+8) to the
 * next node's delta, unlink the node, and link it onto the queue's free list at +0. Restores the
 * previous interrupt mask. Called when a sound voice ends so its pending decay/release/end events
 * never fire.
 */
void remove_queued_events(void *queue, s32 voice) {
    s32 savedInterruptMask;
    void *next;
    void *node;

    savedInterruptMask = set_interrupt_mask(1);
    node = M2C_FIELD(queue, void **, 8);
    if (node != NULL) {
        __repair_rows: {
            next = M2C_FIELD(node, void **, 0);
            if (M2C_FIELD(node, s32 *, 0x10) == voice) {
                if (next != NULL) {
                    M2C_FIELD(next, s32 *, 8) = (s32) (M2C_FIELD(next, s32 *, 8) + M2C_FIELD(node, s32 *, 8));
                }
                alUnlink(node);
                alLink(node, queue);
            }
            node = next;
        }
if (node != NULL) goto __repair_rows;
    }
    set_interrupt_mask(savedInterruptMask);
}

