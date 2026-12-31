extern u32 D_8002D174;
extern f32 D_8002D178[];
/**
 * Sets the sound position word at 0x8002D174 from a non-negative value: the value is multiplied by the
 * scale float at 0x8002D17C and the result is stored as u32 bits, with results of 2^31 or more encoded
 * by subtracting 2^31 and setting the sign bit (the SN64 float-to-u32 conversion). Negative values
 * leave the position unchanged. The neighbouring getter converts this position back using the
 * reciprocal scale at 0x8002D178.
 */
void set_sound_position_scaled(s32 value) {
    f32 scaledValue;
    u32 encodedPosition;
    u32 *positionOut;
    if (value >= 0) {
        scaledValue = (f32)value * D_8002D178[1];
        positionOut = &D_8002D174;
        if (!(*(f32 *)0x201D78 <= scaledValue)) {
            encodedPosition = (s32)scaledValue;
        } else {
            encodedPosition = (s32)(scaledValue - *(f32 *)0x201D78) | 0x80000000;
        }
        *positionOut = encodedPosition;
    }
}

