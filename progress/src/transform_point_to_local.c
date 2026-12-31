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
 * Convert a world-space xyz point into transform-local space: subtract the transform's translation (at
 * +0x24, see MotionTransform in context.h), then multiply the delta by the transform's 3x3 matrix
 * (rows at +0x00/+0x0C/+0x18) into localPoint. Used by mesh visibility, sphere/model contact sweeps
 * and spot-light setup to test points in an instance's local frame.
 */
void transform_point_to_local(void *worldPoint, void *localPoint, void *transform) {
    f32 deltaZ;
    f32 deltaY;
    f32 deltaX;

    deltaX = M2C_FIELD(worldPoint, f32 *, 0) - M2C_FIELD(transform, f32 *, 0x24);
    deltaY = M2C_FIELD(worldPoint, f32 *, 4) - M2C_FIELD(transform, f32 *, 0x28);
    deltaZ = M2C_FIELD(worldPoint, f32 *, 8) - M2C_FIELD(transform, f32 *, 0x2C);
    M2C_FIELD(localPoint, f32 *, 0) = (f32) ((deltaX * M2C_FIELD(transform, f32 *, 0)) + (deltaY * M2C_FIELD(transform, f32 *, 0xC)) + (deltaZ * M2C_FIELD(transform, f32 *, 0x18)));
    M2C_FIELD(localPoint, f32 *, 4) = (f32) ((deltaX * M2C_FIELD(transform, f32 *, 4)) + (deltaY * M2C_FIELD(transform, f32 *, 0x10)) + (deltaZ * M2C_FIELD(transform, f32 *, 0x1C)));
    M2C_FIELD(localPoint, f32 *, 8) = (f32) ((deltaX * M2C_FIELD(transform, f32 *, 8)) + (deltaY * M2C_FIELD(transform, f32 *, 0x14)) + (deltaZ * M2C_FIELD(transform, f32 *, 0x20)));
}

