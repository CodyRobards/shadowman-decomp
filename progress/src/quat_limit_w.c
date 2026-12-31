/**
 * Limits a quaternion's w component from below: when quat[0] (w, in the game's [w,x,y,z] layout) is
 * under wLimit, w is raised to wLimit and x,y,z are scaled by sqrt((ROM constant at 0x2026B4 -
 * wLimit*wLimit) / (x*x+y*y+z*z)) so the quaternion stays unit-length. Used by the trail/fading effect
 * updates and steer_velocity_toward_camera.
 */
void quat_limit_w(f32 *quat, f32 wLimit) {
    f32 scale;
    if (quat[0] < wLimit) {
        scale = (*(f32 *)0x2026B4 - wLimit * wLimit) / (quat[1] * quat[1] + quat[2] * quat[2] + quat[3] * quat[3]);
        scale = __builtin_sqrtf(scale);
        quat[0] = wLimit;
        quat[1] = quat[1] * scale;
        quat[2] = quat[2] * scale;
        quat[3] = quat[3] * scale;
    }
}

