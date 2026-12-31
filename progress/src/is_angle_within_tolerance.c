f32 shortest_angle_difference(f32, f32);
extern f32 gCameraYaw;

/**
 * Returns 1 when the angle obtained by adding bodyYaw and an arc-centre offset (plus a ROM constant)
 * and normalising into 0..360 lies within angularTolerance of the camera yaw.
 */
s32 is_angle_within_tolerance(f32 bodyYaw, f32 arcCenterOffset, f32 angularTolerance) {
    f32 temp_fa0;
    s32 normalizedAngle;
    s32 candidateAngleInt;
    s32 withinTolerance;
    f32 candidateAngle;
    s32 fullTurns;

    candidateAngle = bodyYaw + *(f32 *)0x101F54 + arcCenterOffset;
    temp_fa0 = candidateAngle;
    candidateAngleInt = (s32) temp_fa0;
    fullTurns = candidateAngleInt / 360;
    do { normalizedAngle = candidateAngleInt % 360; } while (0);
    withinTolerance = (!(shortest_angle_difference((f32) normalizedAngle, gCameraYaw) <= angularTolerance)) ? 0 : 1;
    return withinTolerance;
}

