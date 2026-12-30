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
 * Hamilton product of two [w,x,y,z] quaternions into result (result = a * b): w is aw*bw minus the
 * vector dot product, and each vector component combines the w terms with the cross product.
 * euler_triple_to_quaternion uses it to combine the Y and X axis quaternions.
 */
void quat_multiply(void *quatA, void *quatB, void *quatResult) {
    f32 bY;
    f32 aZ;
    f32 aY;
    f32 bW;
    f32 aX;
    f32 bX;
    f32 aW;
    f32 bZ;

    aW = M2C_FIELD(quatA, f32 *, 0);
    bW = M2C_FIELD(quatB, f32 *, 0);
    aX = M2C_FIELD(quatA, f32 *, 4);
    bX = M2C_FIELD(quatB, f32 *, 4);
    aY = M2C_FIELD(quatA, f32 *, 8);
    bY = M2C_FIELD(quatB, f32 *, 8);
    aZ = M2C_FIELD(quatA, f32 *, 0xC);
    bZ = M2C_FIELD(quatB, f32 *, 0xC);
    M2C_FIELD(quatResult, f32 *, 0) = (f32) ((aW * bW) - ((aX * bX) + (aY * bY) + (aZ * bZ)));
    M2C_FIELD(quatResult, f32 *, 4) = (f32) (((aW * bX) + (aX * bW) + (aY * bZ)) - (bY * aZ));
    M2C_FIELD(quatResult, f32 *, 8) = (f32) (((aW * bY) + (aY * bW) + (aZ * bX)) - (bZ * aX));
    M2C_FIELD(quatResult, f32 *, 0xC) = (f32) (((aW * bZ) + (aZ * bW) + (aX * bY)) - (bX * aY));
}

