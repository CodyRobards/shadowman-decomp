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

s32 matrix_set_identity_f();

/* Float 4x4 matrix; the diagonal elements are at +0x00, +0x14, +0x28, +0x3C. */
typedef struct { f32 m[4][4]; } FloatMatrix4;

void make_diagonal_scale_float_matrix(FloatMatrix4 *matrix, f32 scaleX, f32 scaleY, f32 scaleZ) {
    matrix_set_identity_f(matrix);
    matrix->m[0][0] = scaleX;
    matrix->m[1][1] = scaleY;
    matrix->m[2][2] = scaleZ;
    matrix->m[3][3] = *(f32 *)0x1024A4;
}
