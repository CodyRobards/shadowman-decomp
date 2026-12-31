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
 * Transforms a 3-float vector by a 3x3 row-major matrix (no translation): outVec = inVec * matrix,
 * i.e. each output component is the dot product of inVec with one matrix row. Used to rotate offsets,
 * e.g. a pivot-swing object's swing offset.
 */
void transform_vec_by_matrix(void *inVec, void *outVec, void *matrix) {
    f32 inZ;
    f32 inY;
    f32 inX;

    inX = M2C_FIELD(inVec, f32 *, 0);
    inY = M2C_FIELD(inVec, f32 *, 4);
    inZ = M2C_FIELD(inVec, f32 *, 8);
    M2C_FIELD(outVec, f32 *, 0) = (f32) ((inX * M2C_FIELD(matrix, f32 *, 0)) + (inY * M2C_FIELD(matrix, f32 *, 4)) + (inZ * M2C_FIELD(matrix, f32 *, 8)));
    M2C_FIELD(outVec, f32 *, 4) = (f32) ((inX * M2C_FIELD(matrix, f32 *, 0xC)) + (inY * M2C_FIELD(matrix, f32 *, 0x10)) + (inZ * M2C_FIELD(matrix, f32 *, 0x14)));
    M2C_FIELD(outVec, f32 *, 8) = (f32) ((inX * M2C_FIELD(matrix, f32 *, 0x18)) + (inY * M2C_FIELD(matrix, f32 *, 0x1C)) + (inZ * M2C_FIELD(matrix, f32 *, 0x20)));
}

