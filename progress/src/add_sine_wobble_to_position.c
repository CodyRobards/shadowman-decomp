extern f64 math_sin_double(f64);
extern f32 random_scaled(f32);
extern s32 gOverlayEffectAngle;
extern f32 gEffectState[];

/**
 * Adds a sine wobble to the x and z components of pos. The phase combines phaseArg and the global
 * overlay effect angle (each scaled by ROM float constants at 0x215908/0x21590C), and the amplitude is
 * (random_scaled(ROM float 0x215904) + ROM float 0x215910) * gEffectState[5]. Called by the gravity
 * particle update.
 */
void add_sine_wobble_to_position(f32 *pos, f32 phaseArg)
{
    f32 angleOffset = (f32)gOverlayEffectAngle;
    f32 randomAmount = random_scaled(*(f32 *)0x215904);
    f32 scale;
    f64 phase;
    f64 origX;
    f64 xOffset;

    phaseArg = phaseArg * *(f32 *)0x215908;
    angleOffset = angleOffset * *(f32 *)0x21590C;
    phaseArg += angleOffset;
    scale = randomAmount + *(f32 *)0x215910;
    origX = pos[0];
    phase = phaseArg;
    xOffset = math_sin_double(phase);
    xOffset *= scale;
    xOffset *= gEffectState[5];
    pos[0] = origX + xOffset;
    {
        f64 origZ = pos[2];
        f64 zOffset = math_sin_double(phase);
        zOffset *= scale;
        zOffset *= gEffectState[5];
        pos[2] = origZ + zOffset;
    }
}
