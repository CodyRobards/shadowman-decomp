void fft_transform(f32 *complexData, s32 pointCount, s32 twiddleSign, f32 *cosTable, f32 *sinTable, s32 *bitReversalPerm);

typedef struct FftTableParams {
    f32 *cosTable;
    f32 *sinTable;
    s32 *bitReversalPerm;
    s32 pointCount;
} FftTableParams;

/**
 * Runs fft_transform on complexData, taking pointCount and the
 * cos/sine/bit-reversal tables from the FftTableParams block.
 */
void perform_fft_with_precomputed_tables(f32 *complexData, FftTableParams *tableParams, s32 twiddleSign) {
    fft_transform(complexData, tableParams->pointCount, twiddleSign, tableParams->cosTable, tableParams->sinTable, tableParams->bitReversalPerm);
}
