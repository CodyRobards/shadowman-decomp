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

/**
 * Copies count bytes from src to dst one byte at a time (a simple memcpy). Does nothing when count is
 * not positive; used to queue events and load parameters.
 */
void copy_bytes(u8 *src, u8 *dst, s32 count) {
    s32 i;
    u8 *srcPtr;
    u8 *dstPtr;
    u8 byte;

    srcPtr = src;
    dstPtr = dst;
    i = 0;
    if (count > 0) {
        do {
            byte = *srcPtr;
            srcPtr += 1;
            i += 1;
            *dstPtr = byte;
            dstPtr += 1;
        } while (i < count);
    }
}

