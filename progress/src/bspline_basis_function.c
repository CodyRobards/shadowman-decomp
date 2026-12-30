/* machine draft (m2c) for sn-n64-281 -G0 -mips3 -O2 -mgas -meb -mcpu=VR4300 -mhard-float -mfp64, tried by autopilot */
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

/* Warning: Gap in callee-saved word stack region.
 * Saved: [0x10, 0x14, 0x18, 0x1c, 0x20, 0x24, 0x30, 0x34], gap at: 0x28. */
/**
 * Cox-de Boor B-spline basis function: order i over the integer knot vector at knotsBase, evaluated at
 * x; order 1 is the indicator knots[i]<=x<knots[i+1] returning the 1.0f constant at 0x215810, higher
 * orders blend neighbouring bases and drop zero-denominator terms. knotsBase intentionally stays an
 * s32 holding the knot vector address (the matched C's shape).
 */
f32 bspline_basis_function(s32 i, s32 order, s32 knotsBase, f32 x) {
    f32 leftBasis;
    f32 result;
    f32 scaled;
f32 __repair_phase_var_fv0f_2;
    s32 subOrder;
    s32 temp_v0_2;
    
    void *endKnotPtr;
    void *startKnotPtr;
    void *knotPtr;

    if (order == 1) {
        result = 0.0f;
        knotPtr = (i * 4) + knotsBase;
        if (((f32) (*(s32 *)((s8 *)knotPtr + 0)) <= x) && (x < (f32) (*(s32 *)((s8 *)knotPtr + 4)))) {
            result = *(f32 *)0x215810;
        }
    } else {
        do { endKnotPtr = ((i + order) * 4) + knotsBase; } while (0);
        startKnotPtr = (i * 4) + knotsBase;
        if ((*(s32 *)((s8 *)endKnotPtr + (-4))) == (*(s32 *)((s8 *)startKnotPtr + 0))) {
            if ((*(s32 *)((s8 *)endKnotPtr + 0)) == (*(s32 *)((s8 *)startKnotPtr + 4))) {
                result = 0.0f;
            } else {
                f32 rightBasis;
                s32 var_v1_a1;
                s32 var_v0_a1;
                rightBasis = bspline_basis_function(i + 1, order - 1, knotsBase, x);
                var_v0_a1 = (*(s32 *)((s8 *)endKnotPtr + 0));
                var_v1_a1 = (*(s32 *)((s8 *)startKnotPtr + 4));
                scaled = (f32) var_v0_a1 - x;
                result = (scaled / (f32) (var_v0_a1 - var_v1_a1)) * rightBasis;
            }
        } else if ((*(s32 *)((s8 *)endKnotPtr + 0)) == (*(s32 *)((s8 *)startKnotPtr + 4))) {
            f32 leftSubBasis;
            s32 var_v1_a2;
            s32 var_v0_a2;
            leftSubBasis = bspline_basis_function(i, order - 1, knotsBase, x);
            var_v1_a2 = (*(s32 *)((s8 *)startKnotPtr + 0));
            var_v0_a2 = (*(s32 *)((s8 *)endKnotPtr + (-4)));
            __repair_phase_var_fv0f_2 = x - (f32) var_v1_a2;
            result = (__repair_phase_var_fv0f_2 / (f32) (var_v0_a2 - var_v1_a2)) * leftSubBasis;
        } else {
            subOrder = order - 1;
            leftBasis = bspline_basis_function(i, subOrder, knotsBase, x);
            result = (((x - (f32) ((*(s32 *)((s8 *)startKnotPtr + 0)))) / (f32) ((*(s32 *)((s8 *)endKnotPtr + (-4))) - ((*(s32 *)((s8 *)startKnotPtr + 0))))) * leftBasis) + ((((f32) ((s32)((*(s32 *)((s8 *)endKnotPtr + 0)))) - x) / (f32) (((s32)((*(s32 *)((s8 *)endKnotPtr + 0)))) - (*(s32 *)((s8 *)startKnotPtr + 4)))) * bspline_basis_function(i + 1, subOrder, knotsBase, x));
        }
    }
    return result;
}

