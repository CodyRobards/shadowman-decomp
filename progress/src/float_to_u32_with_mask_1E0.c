extern u32 D_80075F50;

/**
 * Converts a float to u32 (explicit signed split at the 2^31 threshold in ROM constant 0x202A90, with
 * the 0x202A98 correction added back for negative results), clears bits 0x1E0, stores the masked
 * result to D_80075F50, and returns it as a float. One of several otherwise-identical twins differing
 * only in threshold address and mask.
 */
f32 float_to_u32_with_mask_1E0(f32 value) {
    f32 threshold = *(f32 *)0x202A90;
    s32 converted;
    f64 asDouble;
    if (threshold <= value) goto do_true;
    converted = (s32)value;
    goto common;
do_true:
    converted = (s32)(value - threshold) | (s32)0x80000000;
common:
    converted &= ~0x1E0;
    D_80075F50 = (u32)converted;
    asDouble = (f64)converted;
    if (converted < 0) {
        asDouble += *(f64 *)0x202A98;
    }
    return (f32)asDouble;
}

