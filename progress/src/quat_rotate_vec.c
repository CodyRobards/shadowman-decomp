/* machine draft (m2c) for sn-n64-281 -G0 -mips3 -O2 -mgas -meb -mcpu=VR4300 -mhard-float -mfp64, tried by autopilot */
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
 * Rotates a 3D vector by a quaternion (w,x,y,z in arg0) using the expanded q*v*q^-1 matrix form,
 * writing the result to out_vec. Used to orient trail/effect geometry and to steer velocity toward the
 * camera.
 */
void quat_rotate_vec(void *quat, void *vec, void *out_vec) {
    f32 xy;
    f32 zx;
    f32 yz;
    f32 z_sq;
    f32 x_sq;
    f32 w_sq;
    f32 w_sq_minus_x_sq;
    f32 vec_z;
    f32 quat_y;
    f32 yw;
    f32 quat_x;
    f32 xw;
    f32 vec_y;
    f32 y_sq;
    f32 quat_w;
    f32 quat_z;
    f32 zw;
    f32 vec_x;

    quat_w = M2C_FIELD(quat, f32 *, 0);
    w_sq = quat_w * quat_w;
    quat_x = M2C_FIELD(quat, f32 *, 4);
    x_sq = quat_x * quat_x;
    quat_y = M2C_FIELD(quat, f32 *, 8);
    y_sq = quat_y * quat_y;
    quat_z = M2C_FIELD(quat, f32 *, 0xC);
    z_sq = quat_z * quat_z;
    xy = quat_x * quat_y;
    yz = quat_y * quat_z;
    zx = quat_z * quat_x;
    xw = quat_x * quat_w;
    zw = quat_z * quat_w;
    yw = quat_y * quat_w;
    vec_y = M2C_FIELD(vec, f32 *, 4);
    vec_z = M2C_FIELD(vec, f32 *, 8);
    vec_x = M2C_FIELD(vec, f32 *, 0);
    w_sq_minus_x_sq = w_sq - x_sq;
    M2C_FIELD(out_vec, f32 *, 0) = (f32) ((vec_x * (((w_sq + x_sq) - y_sq) - z_sq)) + (2.0f * ((vec_y * (xy - zw)) + (vec_z * (zx + yw)))));
    M2C_FIELD(out_vec, f32 *, 4) = (f32) ((vec_y * ((w_sq_minus_x_sq + y_sq) - z_sq)) + (2.0f * ((vec_z * (yz - xw)) + (vec_x * (xy + zw)))));
    M2C_FIELD(out_vec, f32 *, 8) = (f32) ((vec_z * ((w_sq_minus_x_sq - y_sq) + z_sq)) + (2.0f * ((vec_x * (zx - yw)) + (vec_y * (yz + xw)))));
}

