void audio_assert_noop(); extern s32 D_102128,D_10212C; extern double D_102140;
/**
 * Scales a sound's duration by its pitch: returns (s32)((f32)duration / pitch), clamped to INT_MAX
 * when the quotient exceeds the double limit at D_102140; asserts via audio_assert_noop when pitch is
 * 0.0f. Used by handle_sound_event.
 */
s32 scale_time_by_pitch(s32 duration, f32 pitch) {
    f64 value;
    s32 result;
    if (pitch == 0.0f) {
        audio_assert_noop(&D_102128, &D_10212C, 0x11D);
    }
    value = (f64)((f32)duration / pitch);
    result = 0x7FFFFFFF;
    if (!(D_102140 < value)) {
        result = (s32)value;
    }
    return result;
}
