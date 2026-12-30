extern f64 math_sin_double(f64);
extern f32 randomScaled(f32);
extern s32 gOverlayEffectAngle;
extern f32 gEffectState[];

void add_sine_wobble_to_position(f32 *arg0, f32 arg1)
{
    f32 t = (f32)gOverlayEffectAngle;
    f32 a = randomScaled(*(f32 *)0x215904);
    f32 scale;
    f64 phase;
    f64 x;
    f64 z;

    arg1 = arg1 * *(f32 *)0x215908;
    t = t * *(f32 *)0x21590C;
    arg1 += t;
    scale = a + *(f32 *)0x215910;
    x = arg0[0];
    phase = arg1;
    z = math_sin_double(phase);
    z *= scale;
    z *= gEffectState[5];
    arg0[0] = x + z;
    {
        f64 y = arg0[2];
        f64 w = math_sin_double(phase);
        w *= scale;
        w *= gEffectState[5];
        arg0[2] = y + w;
    }
}
