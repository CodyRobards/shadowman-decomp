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

M2C_UNK send_message(M2C_UNK *, M2C_UNK, M2C_UNK); /* extern */
extern M2C_UNK gSiMesgQueue;

/**
 * Releases the controller pad-read lock by sending a null message (flags 0) to the SI message queue
 * gSiMesgQueue. Called after starting a controller/PIF DMA (pad read, status poll, motor on/off) and
 * by the PFS routines.
 */
void release_pad_read_lock(void) {
    send_message(&gSiMesgQueue, 0, 0);
}
