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
 * Copies all 12 floats (the 3x3 rotation plus translation, 48 bytes) from src to dst, one float at a
 * time. Callers use it to snapshot a rotation matrix (e.g. gYawMatrix or the instance rotation matrix)
 * into an object's matrix slot before transforming it further.
 */
void copy_matrix_3x4(f32 *src, f32 *dst) {
    char *srcPtr;
    char *dstPtr;
    f32 value;
    s32 index;

    srcPtr = src;
    dstPtr = dst;
    index = 0;
    do {
        value = *(f32 *)srcPtr;
        srcPtr += 4;
        index += 1;
        *(f32 *)dstPtr = value;
        dstPtr += 4;
    } while (index < 0xC);
}

