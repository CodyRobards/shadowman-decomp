typedef long Mtx_t[4][4]; typedef union { Mtx_t m; long long force_structure_alignment; } Mtx;
/**
 * Convert a 4x4 float matrix into the fixed-point Mtx the RSP expects.
 * Each element of floatMatrix is scaled by the ROM float at 0x10245C
 * (65536.0, the 16.16 fixed-point factor) and the resulting fixed-point
 * words are split across the two halves of the Mtx: the integer parts
 * go to rows 0-1 and the fractional parts to rows 2-3, two s16 elements
 * packed per word. Used by the view/projection matrix builders.
 */
void convert_float_matrix_to_fixed(float floatMatrix[4][4], Mtx *fixedMatrix) {
    int row, pair, fixedFirst, fixedSecond;
    int *dstIntegerParts, *dstFractionParts;
    float fixedScale;
    dstIntegerParts = (int *)&fixedMatrix->m[0][0]; dstFractionParts = (int *)&fixedMatrix->m[2][0];
    row = 0;
    fixedScale = *(float *)(uintptr_t)0x0010245C;
    for (; row<4; row++) {
      for (pair=0; pair<2; pair++) {
        float firstFloat = floatMatrix[row][pair*2];
        float secondFloat = floatMatrix[row][pair*2+1];
        fixedFirst=(long)(firstFloat*fixedScale); fixedSecond=(long)(secondFloat*fixedScale);
        *(dstIntegerParts++)=(fixedFirst&0xffff0000)|((fixedSecond>>16)&0xffff);
        *(dstFractionParts++)=((fixedFirst<<16)&0xffff0000)|(fixedSecond&0xffff);
      }
    }
}
