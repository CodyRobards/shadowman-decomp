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
 * Reset a 3x4 transform to the identity: the 3x3 rotation becomes the
 * identity matrix and the translation becomes zero. Callers use it to
 * initialise a fresh body/viewport transform before filling in their own
 * values (move_body_with_collision, init_viewport_rect).
 */
void set_identity_matrix(Matrix3x4 *matrix) {
    matrix->rotation[0][1] = 0.0f;
    matrix->rotation[0][2] = 0.0f;
    matrix->translation[0] = 0.0f;
    matrix->rotation[1][0] = 0.0f;
    matrix->rotation[1][2] = 0.0f;
    matrix->translation[1] = 0.0f;
    matrix->rotation[2][0] = 0.0f;
    matrix->rotation[2][1] = 0.0f;
    matrix->translation[2] = 0.0f;
    matrix->rotation[0][0] = 1.0f;
    matrix->rotation[1][1] = 1.0f;
    matrix->rotation[2][2] = 1.0f;
}
