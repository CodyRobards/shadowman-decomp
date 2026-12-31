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
 * Transforms the vector (inX, inY, inZ) by the packed 3x3 matrix (row-major,
 * 12-byte rows, no translation): each output component is the dot product of
 * the input with one matrix row. Callers pass e.g. the body rotation matrix
 * at gBody+0x34 to rotate movement/axis vectors into world space.
 */
void transform_vector(f32 inX, f32 inY, f32 inZ, f32 *outVec, f32 *matrix) {
    outVec[0] = (f32) ((inX * matrix[0]) + (inY * matrix[1]) + (inZ * matrix[2]));
    outVec[1] = (f32) ((inX * matrix[3]) + (inY * matrix[4]) + (inZ * matrix[5]));
    outVec[2] = (f32) ((inX * matrix[6]) + (inY * matrix[7]) + (inZ * matrix[8]));
}
