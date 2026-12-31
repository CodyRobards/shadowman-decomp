/* machine draft (m2c) for sn-n64-281 -G0 -mips3 -O2 -mgas -meb -mcpu=VR4300 -mhard-float -mfp64, tried by autopilot */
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

s32 alLink(void *, void *);                     /* extern */
s32 alUnlink(void *);                           /* extern */
s32 copy_bytes(void *, s16 *, s32);      /* extern */
s32 set_interrupt_mask(s32);                             /* extern */

/**
 * With interrupts masked, takes the event queue's head event (at +0x8), unlinks it, copies its 16-byte
 * payload at +0xC into the caller's buffer, relinks it into the queue, and returns its word at +0x8.
 * An empty queue writes -1 into the buffer and returns 0.
 */
s32 alEvtqNextEvent(void *evtq, s16 *event) {
    s32 savedMask;
    s32 result;
    void *headEvent;

    savedMask = set_interrupt_mask(1);
    headEvent = (*(void **)((s8 *)evtq + 8));
    if (headEvent != NULL) {
        alUnlink(headEvent);
        copy_bytes(headEvent + 0xC, event, 0x10);
        alLink(headEvent, evtq);
        result = (*(s32 *)((s8 *)headEvent + 8));
    } else {
        *event = -1;
        result = 0;
    }
    set_interrupt_mask(savedMask);
    return result;
}

