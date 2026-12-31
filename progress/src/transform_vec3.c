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
 * Transform a 3-vector by a 3x4 matrix: each output component is the input vector dotted with the
 * corresponding matrix column, so outVec is inVec times the matrix's 3x3 part (the translation column
 * is not added).
 */
void transform_vec3(void *inVec, void *outVec, void *matrix) {
    f32 inZ;
    f32 inY;
    f32 inX;

    inX = M2C_FIELD(inVec, f32 *, 0);
    inY = M2C_FIELD(inVec, f32 *, 4);
    inZ = M2C_FIELD(inVec, f32 *, 8);
    M2C_FIELD(outVec, f32 *, 0) = (f32) ((inX * M2C_FIELD(matrix, f32 *, 0)) + (inY * M2C_FIELD(matrix, f32 *, 0xC)) + (inZ * M2C_FIELD(matrix, f32 *, 0x18)));
    M2C_FIELD(outVec, f32 *, 4) = (f32) ((inX * M2C_FIELD(matrix, f32 *, 4)) + (inY * M2C_FIELD(matrix, f32 *, 0x10)) + (inZ * M2C_FIELD(matrix, f32 *, 0x1C)));
    M2C_FIELD(outVec, f32 *, 8) = (f32) ((inX * M2C_FIELD(matrix, f32 *, 8)) + (inY * M2C_FIELD(matrix, f32 *, 0x14)) + (inZ * M2C_FIELD(matrix, f32 *, 0x20)));
}

