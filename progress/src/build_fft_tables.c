typedef struct {
    f32 *cosTable;
    f32 *sinTable;
    s32 *index;
    s32 n;
} FftTables;
extern FftTables gFftTableStorage;
extern const f32 D_00102870;
f32 math_cos(f32);
f32 math_sin(f32);

/* Builds the static FFT tables for transform length n: cos/sin twiddles (sin negated) for the first n/2 bins at angles i*2pi/n, and the bit-reversal permutation (identity, then swapped by the incremental revIndex algorithm) used by fft_transform; records n and returns the shared storage. */ FftTables *build_fft_tables(s32 n) {
    FftTables *tables;
    s32 i;
    
    s32 revIndex;
    s32 len;
    s32 temp;
    s32 *index;
    f32 angle;
    s32 half;
    s32 __repair_half_1;
    s32 twice;
    half = n >> 1;
    tables = &gFftTableStorage;

    loop_goto_1:
    {
        /*__repair_loop_weight*/{{{ i = 0; }}}
        if (i < half) {
            f32 circle;
            f32 count;
            circle = *(const f32 *)0x102870;
            count = (f32)n;
            do {
                angle = (f32)i * circle / count;
                tables->cosTable[i] = math_cos(angle);
                tables->sinTable[i] = -math_sin(angle);
                i++;
            } while (i < half);
        }
    }
    if (0)
    {
        goto loop_goto_1;
    }
    __repair_half_1 = 0;
    index = tables->index;
    twice = n << 1;
    for (; __repair_half_1 < n; __repair_half_1++) {
        index[__repair_half_1] = __repair_half_1;
    }
    revIndex = 1;
    for (__repair_half_1 = 1; __repair_half_1 <= twice; __repair_half_1 += 2) {
        if (revIndex > __repair_half_1) {
            temp = index[(revIndex - 1) / 2];
            index[(revIndex - 1) / 2] = index[(__repair_half_1 - 1) / 2];
            index[(__repair_half_1 - 1) / 2] = temp;
        }
        len = n;
        while (len >= 2 && revIndex > len) {
            revIndex -= len;
            len >>= 1;
        }
        revIndex += len;
    }
    tables->n = n;
    return tables;
}

