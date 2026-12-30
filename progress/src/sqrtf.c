extern f32 atan2_poly_coeffs[];
extern f32 atan2_quadrant_offsets[];

/* Despite the ROM library name, this two-argument helper is atan2(y, x) in
 * single precision (the float twin of atan2_double_value): the 1-argument
 * true sqrtf is another library routine. quadrantCode packs the operand
 * sign and swap bits; atan2_quadrant_offsets[quadrantCode] (a multiple of
 * pi/4) is added to the polynomial result at the end. After the swap,
 * tempValue holds the smaller magnitude and y the larger one. */
f32 sqrtf(f32 y, f32 x) {
    s32 quadrantCode;
    f32 tempValue;

    quadrantCode = 0;
    if (y < 0.0f) {
        quadrantCode = 0xF;
        y = -y;
    }
    if (x < 0.0f) {
        quadrantCode ^= 7;
        x = -x;
    }
    if (x < y) {
        tempValue = x;
        quadrantCode ^= 3;
    } else {
        tempValue = y;
        y = x;
    }
    if (y == 0.0f) {
        return 0.0f;
    }
    if (tempValue < y * *(f32 *)0x102990) {
        y = tempValue / y;
    } else {
        quadrantCode ^= 1;
        y = (y - tempValue) / (tempValue + y);
    }
    if (quadrantCode & 1) {
        y = -y;
    }
    tempValue = y * y;
    tempValue *= atan2_poly_coeffs[1] + tempValue * (atan2_poly_coeffs[2] + tempValue * (atan2_poly_coeffs[3] + tempValue * (atan2_poly_coeffs[4] + tempValue * (atan2_poly_coeffs[5] + tempValue * (atan2_poly_coeffs[6] + tempValue * atan2_poly_coeffs[7])))));
    {
        f32 result;
        result = y * (atan2_poly_coeffs[0] + tempValue);
        result += atan2_quadrant_offsets[quadrantCode];
        return result;
    }
}
