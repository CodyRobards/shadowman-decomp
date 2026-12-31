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

/* Plain 3-float vector (a point/direction). */
typedef struct {
    f32 x, y, z;
} ShadowVec3;

/* 3x3 matrix as f32[9] (e.g. gView->mtx), indexed m[column][row]:
 * column c is the three consecutive floats m[c][0..2]. */
typedef struct {
    f32 m[3][3];
} ShadowMat3;

/**
 * Transforms the vector (inX, inY, inZ) by the 3x3 matrix and writes the
 * result to out: out = column0*inX + column1*inY + column2*inZ, so
 * out.x = inX*m[0][0] + inY*m[1][0] + inZ*m[2][0] (likewise for y/z).
 * Used to rotate points into view/object space, e.g. the frustum corners
 * in build_view_frustum_planes. No translation is applied.
 */
void transform_vector_by_matrix(f32 inX, f32 inY, f32 inZ, ShadowVec3 *out, ShadowMat3 *matrix) {
    out->x = (inX * matrix->m[0][0]) + (inY * matrix->m[1][0]) + (inZ * matrix->m[2][0]);
    out->y = (inX * matrix->m[0][1]) + (inY * matrix->m[1][1]) + (inZ * matrix->m[2][1]);
    out->z = (inX * matrix->m[0][2]) + (inY * matrix->m[1][2]) + (inZ * matrix->m[2][2]);
}
