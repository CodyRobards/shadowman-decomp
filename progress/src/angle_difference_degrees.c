/**
 * Returns the smallest absolute difference between two angles in degrees (0..180): both angles are
 * normalized into 0..359, then if the absolute gap exceeds 180 it is folded back by subtracting it
 * from 360. Used to test angular proximity (e.g. within 41 degrees).
 */
s32 angle_difference_degrees(s32 angleA, s32 angleB) {
    s32 difference;
    if (angleA < 0) {
        do { angleA += 360; } while (angleA < 0);
    }
    angleA = angleA % 360;
    if (angleB < 0) {
        do { angleB += 360; } while (angleB < 0);
    }
    angleB = angleB % 360;
    difference = __builtin_abs(angleA - angleB);
    if (difference >= 181) {
        difference = __builtin_abs(difference - 360);
    }
    return difference;
}

