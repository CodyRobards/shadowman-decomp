u64 convert_f32_to_u64(f32 a);

s64 func_8011E3B0(f32 a) {
    if (a < 0.0f) {
        s64 r = convert_f32_to_u64(-a);
        return -r;
    }
    return convert_f32_to_u64(a);
}

