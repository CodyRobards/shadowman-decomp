/* machine draft (m2c) for sn-n64-281 -G0 -mips3 -O2 -mgas -meb -mcpu=VR4300 -mhard-float -mfp64, tried by autopilot */
#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (((struct { __typeof__(*(type_ptr)0) v; } *)((s8 *)(expr) + (offset)))->v)
#define M2C_BITWISE(type, expr) ((type)(expr))
#define M2C_ERROR(desc) (0)
#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif

f32 math_cos(f32);                             /* extern */
s32 matrix_set_identity_f();
f32 math_sin(f32);                             /* extern */

/**
 * Builds a perspective projection matrix (4x4 float, row-major) in place from fovy, aspect and
 * near/far planes, uniformly scaled by scale. If perspNorm is non-NULL it stores a clamped
 * normalization value derived from 1/(near+far) for later fixed-point conversion. ROM float constants
 * are kept as absolute addresses because their pool mapping is required to match.
 */
void make_perspective_projection_matrix(f32 *matrix, s16 *perspNorm, f32 fovy, f32 aspect, f32 nearZ, f32 farZ, f32 scale) {
    char *rowPtr;
    s16 *perspOut;
    char *elemPtr;
    f32 angle;
    f32 cosAngle;
    f32 cotAngle;
    f32 perspValue;
    f32 perspLimit;
    f32 nearPlusFar;
    f32 nearMinusFar;
    u16 invalidPersp;
    s32 perspBits;
    s32 col;
    s32 row;

    rowPtr = matrix;
    perspOut = perspNorm;
    matrix_set_identity_f(matrix);
    angle = fovy * *(f32 *)0x102488 * *(f32 *)0x10248C;
    cosAngle = math_cos(angle);
    cotAngle = cosAngle / math_sin(angle);
    M2C_FIELD(rowPtr, f32 *, 0) = cotAngle / aspect;
    M2C_FIELD(rowPtr, f32 *, 0x14) = cotAngle;
    M2C_FIELD(rowPtr, s32 *, 0x3C) = 0;
    M2C_FIELD(rowPtr, f32 *, 0x2C) = *(f32 *)(f32 *)0x102490;
    M2C_FIELD(rowPtr, f32 *, 0x28) = (f32) ((nearZ + farZ) / (nearMinusFar = nearZ - farZ));
    M2C_FIELD(rowPtr, f32 *, 0x38) = (f32) ((2.0f * nearZ * farZ) / nearMinusFar);
    row = 0;
    do {
        col = 0;
        elemPtr = rowPtr;
loop_2:
        col += 1;
        *(f32 *)elemPtr *= scale;
        elemPtr += 4;
        if (col < 4) {
            goto loop_2;
        }
        row += 1;
        rowPtr += 0x10;
    } while (row < 4);
    if (perspOut != NULL) {
        nearPlusFar = nearZ + farZ;
        invalidPersp = 0xFFFF;
        if (!(nearPlusFar <= *(f32 *)0x102494)) {
            s16 one;
            perspLimit = *(f32 *)0x10249C;
            perspValue = *(f32 *)0x102498 / nearPlusFar;
            if (perspLimit <= perspValue) goto do_true;
            *perspOut = perspBits = (s32) perspValue;
            goto common;
do_true:
            { s32 hi; f32 d; d = perspValue - perspLimit; hi = 0x80000000; perspBits = (s32) d; perspBits |= hi; }
            *perspOut = perspBits;
common:
            one = 1;
            if (!(perspBits & 0xFFFF)) {
                *perspOut = one; goto block_12;
            }
        } else {
*perspOut = invalidPersp;
block_12: ;
        }
    }
}

