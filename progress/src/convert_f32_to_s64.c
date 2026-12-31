u64 convert_f32_to_u64(f32 value);

/** Converts a float to s64: negates a negative input before calling
 * convert_f32_to_u64, then negates the unsigned magnitude back.
 * Used by set_text_value to render signed numeric menu values. */
s64 convert_f32_to_s64(f32 value) {
    if (value < 0.0f) {
        s64 magnitude = convert_f32_to_u64(-value);
        return -magnitude;
    }
    return convert_f32_to_u64(value);
}
