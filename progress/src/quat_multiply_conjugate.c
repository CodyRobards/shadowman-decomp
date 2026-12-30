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
 * Computes the quaternion product quatA * conjugate(quatB) for unit
 * quaternions in (w, x, y, z) order, writing the result to out_quat.
 * Sibling of quat_multiply (the plain product): negating quatB's
 * vector part first makes this the relative rotation that takes
 * quatB's orientation to quatA's. Reached indirectly (no direct
 * callers found); neighbours quat_rotate_vec use the same layout.
 */
void quat_multiply_conjugate(void *quatA, void *quatB, void *out_quat) {
    f32 a_w;
    f32 b_w;
    f32 a_x;
    f32 neg_b_x;
    f32 a_y;
    f32 neg_b_y;
    f32 a_z;
    f32 neg_b_z;

    a_w = M2C_FIELD(quatA, f32 *, 0);
    b_w = M2C_FIELD(quatB, f32 *, 0);
    a_x = M2C_FIELD(quatA, f32 *, 4);
    neg_b_x = -M2C_FIELD(quatB, f32 *, 4);
    a_y = M2C_FIELD(quatA, f32 *, 8);
    neg_b_y = -M2C_FIELD(quatB, f32 *, 8);
    a_z = M2C_FIELD(quatA, f32 *, 0xC);
    neg_b_z = -M2C_FIELD(quatB, f32 *, 0xC);
    M2C_FIELD(out_quat, f32 *, 0) = (f32) ((a_w * b_w) - ((a_x * neg_b_x) + (a_y * neg_b_y) + (a_z * neg_b_z)));
    M2C_FIELD(out_quat, f32 *, 4) = (f32) (((a_w * neg_b_x) + (a_x * b_w) + (a_y * neg_b_z)) - (neg_b_y * a_z));
    M2C_FIELD(out_quat, f32 *, 8) = (f32) (((a_w * neg_b_y) + (a_y * b_w) + (a_z * neg_b_x)) - (neg_b_z * a_x));
    M2C_FIELD(out_quat, f32 *, 0xC) = (f32) (((a_w * neg_b_z) + (a_z * b_w) + (a_x * neg_b_y)) - (neg_b_x * a_y));
}
