typedef struct {
    unsigned char pad_0[16];
    float rsinc;
    float rsval;
    unsigned char pad_18[4];
    float rsgain;
} __repair_record_arg0;

/**
 * Advances the delay line's resampler position rsval by rsinc times the
 * sample count, wrapping it back by the ROM constant at 0x1023BC when it
 * passes the threshold at 0x1023B8, then returns rsgain times the distance
 * of the wrapped position from the target constant at 0x1023C0. The caller
 * (fx_load_output_buffer) divides this servo error by the delay length to
 * nudge the resampling ratio for this block.
 */
f32 compute_delay_resample_correction(void *arg0, s32 sampleCount) {
    __repair_record_arg0 *delay = (__repair_record_arg0 *)arg0;
    f32 advanced;
    f32 wrapped;
    f32 servoError;

    advanced = delay->rsval + delay->rsinc * ((f32)sampleCount);
    delay->rsval = advanced;
    wrapped = advanced;
    if (*((f32 *)0x1023B8) < advanced) {
        wrapped = advanced - *((f32 *)0x1023BC);
    }
    delay->rsval = wrapped;
    servoError = wrapped;
    if (wrapped < 0.0f) {
        servoError = -wrapped;
    }
    servoError = servoError - *((f32 *)0x1023C0);
    return delay->rsgain * servoError;
}
