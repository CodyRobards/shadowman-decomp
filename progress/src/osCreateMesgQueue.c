/* identical to osCreateMesgQueue in PENNY RACERS (local match library) (matched), with its names changed by decompdecomp */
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

extern M2C_UNK D_800285D0;

/**
 * Initializes an OS message queue in place: both embedded thread queues (+0x00 and +0x04) are pointed
 * at the shared dummy sentinel D_800285D0, the +0x08/+0x0C queue counts are zeroed, the message
 * capacity count is stored at +0x10, and the caller-supplied message buffer pointer msgBlock at +0x14.
 * Standard libultra osCreateMesgQueue.
 */
void osCreateMesgQueue(void *queue, s32 msgBlock, s32 count) {
    M2C_FIELD(queue, M2C_UNK **, 0) = &D_800285D0;
    M2C_FIELD(queue, M2C_UNK **, 4) = &D_800285D0;
    M2C_FIELD(queue, s32 *, 8) = 0;
    M2C_FIELD(queue, s32 *, 0xC) = 0;
    M2C_FIELD(queue, s32 *, 0x10) = count;
    M2C_FIELD(queue, s32 *, 0x14) = msgBlock;
}

