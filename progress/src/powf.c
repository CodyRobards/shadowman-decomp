f32 expf(f32);
f32 logf(f32);

/**
 * Float power x^y. Returns 1 for a zero exponent (nonzero base), 0 for a zero base or a negative base
 * with a non-integer exponent; integer exponents are computed by repeated multiplication/division,
 * other exponents via expf(y * logf(x)). Used for gamma LUT and camera-motion easing.
 */
f32 powf(f32 x, f32 y) {
    s32 exponentInt = (s32)y;
    f32 power;

    if (x != 0.0f && y == 0.0f) {
        return 1.0f;
    }
    if (x == 0.0f) {
        return 0.0f;
    }
    if (x < 0.0f && y != (f32)exponentInt) {
        return 0.0f;
    }
    if ((f64)y != (f64)exponentInt) {
        x = expf(y * logf(x));
    } else if (y > 0.0f) {
        power = x;
        y--;
        while (y-- != 0.0f) {
            x *= power;
        }
    } else {
        power = 1.0f;
        while (y++ != 0.0f) {
            power /= x;
        }
        x = power;
    }
    return x;
}
