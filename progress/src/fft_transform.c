/**
 * In-place radix-2 FFT over pointCount complex samples stored as interleaved
 * real/imaginary float pairs: first swaps each pair into bit-reversed order
 * using bitReversalPerm, then runs Cooley-Tukey butterfly stages (span
 * doubling each stage) with the cos table and the sign-scaled negated-sin
 * table built by build_fft_tables. twiddleSign multiplies the sine twiddles
 * (-1 from the IMDCT caller, flipping the transform direction). The
 * do { } while (0) wrappers and the goto loop are match-required scaffolding.
 */
void fft_transform(f32 *complexData, s32 pointCount, s32 twiddleSign, f32 *cosTable, f32 *sinTable, s32 *bitReversalPerm) {
    s32 sample, block, index, stride, halfLength, span, blockCount;
    f32 cosFactor, sinFactor, twiddledReal, twiddledImag, tmp;

    for (sample = 0; sample < pointCount; sample++) {
        if (sample < bitReversalPerm[sample]) {
            twiddledReal = complexData[sample * 2];
            complexData[sample * 2] = complexData[bitReversalPerm[sample] * 2];
            complexData[bitReversalPerm[sample] * 2] = twiddledReal;
            twiddledReal = complexData[sample * 2 + 1];
            complexData[sample * 2 + 1] = complexData[bitReversalPerm[sample] * 2 + 1];
            complexData[bitReversalPerm[sample] * 2 + 1] = twiddledReal;
        }
    }
    span = 2;
    blockCount = 1;
    halfLength = pointCount >> 1;
    pointCount <<= 1;
    while (halfLength > 0) {
        f32 *cosWeights;
        f32 *sinWeights;
        f32 signFactor;
        do { block = 0; } while (0);
        if (block < blockCount) {
            signFactor = (f32)twiddleSign;
            stride = span * 2;
            sinWeights = sinTable; cosWeights = cosTable;
        loop_0:
            index = block * 2;
            sinFactor = signFactor * *sinWeights; cosFactor = *cosWeights;
            do { for (; index < pointCount; index += stride) {
                twiddledReal = cosFactor * complexData[index + span] - sinFactor * complexData[index + span + 1];
                twiddledImag = cosFactor * complexData[index + span + 1] + sinFactor * complexData[index + span];
                complexData[index + span] = complexData[index] - twiddledReal;
                complexData[index + span + 1] = complexData[index + 1] - twiddledImag;
                complexData[index] += twiddledReal;
                complexData[index + 1] += twiddledImag;
            }
            sinWeights += halfLength;
            cosWeights += halfLength;
            block++; } while (0);
            if (block < blockCount) { index = block * 2; goto loop_0; }
        }
        halfLength >>= 1;
        blockCount *= 2;
        span *= 2;
    }
}
