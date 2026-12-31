/* machine draft (m2c) for sn-n64-281 -G0 -mips3 -O2 -mgas -meb -mcpu=VR4300 -mhard-float -mfp64, tried by autopilot */
/**
 * Fill outputTable[0..rampLastIndex+leadingZeros] with leadingZeros zeroes, then the ramp 1, 2, ... up
 * to rampLastIndex-leadingZeros+1, then repeat rampLastIndex-leadingZeros+2 for the remaining entries.
 * Does nothing when rampLastIndex+leadingZeros is negative.
 */
void fill_zero_ramp_plateau_table(s32 *outputTable, s32 rampLastIndex, s32 leadingZeros) {
    char *cursor;
    s32 lastIndex;
    s32 index;

    cursor = outputTable;
    lastIndex = rampLastIndex + leadingZeros;
    index = 0;
    if (lastIndex >= 0) {
        do {
            if (index < leadingZeros) {
                *(s32 *)cursor = 0;
            } else if (rampLastIndex >= index) {
                *(s32 *)cursor = (index - leadingZeros) + 1;
            } else {
                *(s32 *)cursor = (rampLastIndex - leadingZeros) + 2;
            }
            index += 1;
            cursor += 4;
        } while (lastIndex >= index);
    }
}

