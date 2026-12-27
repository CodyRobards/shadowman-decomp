#include "common.h"

f32 func_8011BBC0(f32);
f32 func_8011BCC0(f32);

f32 func_8011BA50(f32 x, f32 y) {
    s32 n = (s32)y;
    f32 z;

    if (x != 0.0f && y == 0.0f) {
        return 1.0f;
    }
    if (x == 0.0f) {
        return 0.0f;
    }
    if (x < 0.0f && y != (f32)n) {
        return 0.0f;
    }
    if ((f64)y != (f64)n) {
        x = func_8011BBC0(y * func_8011BCC0(x));
    } else if (y > 0.0f) {
        z = x;
        y--;
        while (y-- != 0.0f) {
            x *= z;
        }
    } else {
        z = 1.0f;
        while (y++ != 0.0f) {
            z /= x;
        }
        x = z;
    }
    return x;
}
