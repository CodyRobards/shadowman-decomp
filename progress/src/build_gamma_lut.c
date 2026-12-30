f32 powf(f32, f32);
extern u16 gGammaValue;
extern u8 gGammaLut[];
#define MIN(a, b) (((a) < (b)) ? (a) : (b))
/**
 * Rebuilds the 256-entry gamma LUT from gGammaValue. The first five entries use a linear ramp
 * (slope*(i/255) scaled to 255); the rest use an sRGB-style pow curve, pow(i/255,
 * exponent*0.1)*1.099-0.099, clamped to 255.
 */
void build_gamma_lut(void) {
    f32 gammaExponent = 4.5f - gGammaValue * 0.02f;
    u32 i;

    for (i = 0; i < 256; i++) {
        if (i < 5) {
            gGammaLut[i] = (u32) MIN(gammaExponent * (i * 0.003921569f) * 255.0f, 255.0f);
        } else {
            gGammaLut[i] = (u32) MIN((powf(i * 0.003921569f, gammaExponent * 0.1f) * 1.099f - 0.099f) * 255.0f, 255.0f);
        }
    }
}
