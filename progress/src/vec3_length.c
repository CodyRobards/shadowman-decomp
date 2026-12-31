extern float sqrtf(float);

/**
 * Euclidean length of a 3D vector given as separate x/y/z components: returns sqrt(x*x + y*y + z*z). A
 * zero vector takes the early return, yielding the zero constant instead of a length; used by
 * update_effect for effect sizing.
 */
f32 vec3_length(f32 x, f32 y, f32 z) {
    f32 sumOfSquares;
    f32 sqrtArg;
    sumOfSquares = (x * x) + (y * y) + (z * z);
    sqrtArg = *(f32 *)0x20A1BC;
    if (sumOfSquares != 0.0f) {
        sqrtArg = sumOfSquares;
    }
    if (sqrtf(sqrtArg) != 0.0f) {
        sqrtArg = *(f32 *)0x20A1C0;
        if (sumOfSquares != 0.0f) {
            sqrtArg = sumOfSquares;
        }
        return sqrtf(sqrtArg);
    }
    return *(f32 *)0x20A1C4;
}

