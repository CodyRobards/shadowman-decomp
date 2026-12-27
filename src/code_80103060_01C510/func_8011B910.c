#include "common.h"

f64 func_8011B910(f64 arg0) {
    f64 t;
    f64 z;
    f64 w;
    s32 n;
    f64 temp2;
    do { do { do { t = arg0 * 0.31830987732601135; } while (0); } while (0); } while (0);

    {
        f64 c;
        f64 base;
        c = 0.0;
        base = -0.5;
        if (c <= arg0) {
            n = (s32)(t + 0.5);
        } else {
            n = (s32)(t + base);
        }
    }
    do {
  f32 temp; temp = 3.1415927f; arg0 -= (f64)((f32)n * temp); } while (0);
    z = arg0 * arg0;
    w = z * z;
    w *= z * (z * (z * (z * (z * (z * 4.7794772561329454e-14 + -1.147074536050896e-11) + 2.0876755879584152e-09) + -2.755731998149713e-07) + 2.4801587642286904e-05) + -0.0013888889225199819) + 0.04166666790843009;
    arg0 = 1.0 - z * 0.5 + w;
    if (n & 1) {
        return -arg0;
    }
    return arg0;
}
