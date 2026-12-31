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
 * Transform inputPoint (an xyz point) by one motion entry and store the
 * result in outputPoint. motionObject holds a table of 0x40-byte motion
 * transforms at +0x40; entry transformIndex is a 3x3 matrix (floats at
 * +0x00..+0x20) plus a translation vector at +0x24. Each output component
 * is inputPoint dotted with one matrix row plus the matching translation
 * component. The M2C_FIELD offsets are kept as written because plain
 * struct indexing changes register allocation; see MotionTransform in
 * context.h for the layout. Used by the camera-motion, actor-motion and
 * weapon/effect code to place a point defined in a motion's local space.
 */
void transform_motion_point(void *motionObject, s32 transformIndex, void *inputPoint, void *outputPoint) {
    f32 inputZ;
    f32 inputY;
    f32 inputX;
    void *transform;

    inputX = M2C_FIELD(inputPoint, f32 *, 0);
    transform = (void *)((transformIndex << 6) + M2C_FIELD(motionObject, s32 *, 0x40));
    inputY = M2C_FIELD(inputPoint, f32 *, 4);
    inputZ = M2C_FIELD(inputPoint, f32 *, 8);
    M2C_FIELD(outputPoint, f32 *, 0) = (f32) ((inputX * M2C_FIELD(transform, f32 *, 0)) + (inputY * M2C_FIELD(transform, f32 *, 4)) + (inputZ * M2C_FIELD(transform, f32 *, 8)) + M2C_FIELD(transform, f32 *, 0x24));
    M2C_FIELD(outputPoint, f32 *, 4) = (f32) ((inputX * M2C_FIELD(transform, f32 *, 0xC)) + (inputY * M2C_FIELD(transform, f32 *, 0x10)) + (inputZ * M2C_FIELD(transform, f32 *, 0x14)) + M2C_FIELD(transform, f32 *, 0x28));
    M2C_FIELD(outputPoint, f32 *, 8) = (f32) ((inputX * M2C_FIELD(transform, f32 *, 0x18)) + (inputY * M2C_FIELD(transform, f32 *, 0x1C)) + (inputZ * M2C_FIELD(transform, f32 *, 0x20)) + M2C_FIELD(transform, f32 *, 0x2C));
}
