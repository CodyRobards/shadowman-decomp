extern char gEffectState[];
extern f32 D_80030F70;

/**
 * Updates an effect part's rotation in the draw object: only runs for effect type 3; channel 0 sets
 * the object's Y rotation from a ROM default and channel 1 zeroes it. For the first part (partIndex 0)
 * it advances the shared rotation accumulator at 0x80030F70 by this channel's rotation value and
 * stores it as the object's X rotation, then steps the channel's rotation value up or down (direction
 * from the channel's effect-index byte) by the float at effect-state+0x14, clamping toward the ROM
 * limits.
 */
void update_effect_part_rotation(s32 channel, char *drawObj, s32 partIndex) {
    char *effectState = gEffectState;
    if (*(s32 *)(effectState + channel * 4 + 0x30) != 3) return;
    switch (channel) {
    case 0:
        *(f32 *)(drawObj + 0x1C) = *(f32 *)0x20E330;
        break;
    case 1:
        *(s32 *)(drawObj + 0x1C) = 0;
        break;
    }
    if (partIndex == 0) {
        f32 currentRotation;
        f32 accumulatedRotation = D_80030F70;
        char *effectStateInner = gEffectState;
        f32 *rotationValue = (f32 *)(effectStateInner + channel * 16 + 0x6C);
        D_80030F70 = accumulatedRotation + *rotationValue;
        *(f32 *)(drawObj + 0x18) = D_80030F70;
        if (*(u8 *)(effectStateInner + channel + 0x48) == 1) {
            currentRotation = *rotationValue;
            if (currentRotation < *(f32 *)0x20E334) {
                *rotationValue = currentRotation + *(f32 *)(effectStateInner + 0x14) * *(f32 *)0x20E338;
            }
        } else {
            currentRotation = *rotationValue;
            if (*(f32 *)0x20E33C < currentRotation) {
                *rotationValue = currentRotation - *(f32 *)(effectStateInner + 0x14) * *(f32 *)0x20E340;
            } else {
                *rotationValue = *(f32 *)0x20E33C;
            }
        }
    }
}

