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
 * Transforms the point (inX, inY, inZ) by the 4x4 matrix, writing the
 * result to outX/outY/outZ. Each output is a column of the row-major
 * matrix dotted with the input point, plus the fourth-row entry, so
 * the last row acts as the translation.
 */
void transform_by_matrix_column(Matrix4f *matrix, f32 inX, f32 inY, f32 inZ, f32 *outX, f32 *outY, f32 *outZ) {
    *outX = (matrix->m[0][0] * inX) + (matrix->m[1][0] * inY) + (matrix->m[2][0] * inZ) + matrix->m[3][0];
    *outY = (matrix->m[0][1] * inX) + (matrix->m[1][1] * inY) + (matrix->m[2][1] * inZ) + matrix->m[3][1];
    *outZ = (matrix->m[0][2] * inX) + (matrix->m[1][2] * inY) + (matrix->m[2][2] * inZ) + matrix->m[3][2];
}
