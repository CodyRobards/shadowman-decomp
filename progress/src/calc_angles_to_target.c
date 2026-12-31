f32 func_8011B7E0(f32, f32);

/**
 * Computes the yaw (outAngles[1]) and pitch (outAngles[0]) from sourcePos to targetPos using the
 * two-argument helper func_8011B7E0 (atan2-style) on the horizontal and vertical differences, scaled
 * and wrapped to positive angles; outAngles[2] is set to 0.
 */
void calc_angles_to_target(f32 *sourcePos, f32 *targetPos, f32 *outAngles) {
    f32 dx;
    f32 dy;
    f32 dz;
    f32 scale;
    f32 angle;

    outAngles[2] = 0.0f;
    dz = targetPos[2] - sourcePos[2];
    dx = targetPos[0] - sourcePos[0];
    dy = targetPos[1] - sourcePos[1];
    angle = -((func_8011B7E0(dz, dx) - *(f32 *)0x2023E4) * (scale = *(f32 *)0x2023E8));
    if (angle < 0.0f) {
        angle += *(f32 *)0x2023EC;
    }
    do {
        do {
            outAngles[1] = angle;
            angle = func_8011B7E0(dy, sqrtf(dx * dx + dz * dz));
        } while (0);
    } while (0);
    angle = -(angle * scale);
    if (angle < 0.0f) {
        angle += *(f32 *)0x2023F0;
    }
    outAngles[0] = angle;
}
