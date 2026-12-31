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
 * Smallest absolute difference between two angles in degrees: wraps the second angle by one full turn
 * into range, then folds a difference over a half turn back to fullTurn - difference.
 */
f32 shortest_angle_difference(f32 firstAngle, f32 secondAngle) {
    f32 fullTurn;
    f32 normalizedSecondAngle;
    f32 angleDifference;

    normalizedSecondAngle = secondAngle;
    if (normalizedSecondAngle < 0.0f) {
        normalizedSecondAngle += *(f32 *)0x101F48;
    }
    fullTurn = *(f32 *)0x101F4C;
    if (fullTurn < normalizedSecondAngle) {
        normalizedSecondAngle -= fullTurn;
    }
    angleDifference = fabsf(firstAngle - normalizedSecondAngle);
    if (*(f32 *)0x101F50 < angleDifference) {
        angleDifference = fullTurn - angleDifference;
    }
    return angleDifference;
}

