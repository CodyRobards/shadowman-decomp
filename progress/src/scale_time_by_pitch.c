void audio_assert_noop(); extern s32 D_102128,D_10212C; extern double D_102140;
s32 scale_time_by_pitch(s32 arg0, f32 arg1) {
    f64 value;
    s32 result;
    if (arg1 == 0.0f) {
        audio_assert_noop(&D_102128, &D_10212C, 0x11D);
    }
    value = (f64)((f32)arg0 / arg1);
    result = 0x7FFFFFFF;
    if (!(D_102140 < value)) {
        result = (s32)value;
    }
    return result;
}
