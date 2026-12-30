extern u16 gMdctBandEnds[];
extern f32 gMdctBandDivisors[];

/* One compressed audio frame's spectrum: a selector per band (only the
 * first 16 are used) followed by the 256 quantized samples. */
typedef struct {
    s16 selectors[0x50];
    s16 samples[0x100];
} SpectrumFrame;

/**
 * Dequantize a frame's spectrum into 256 floats: for each of the 16 bands,
 * the samples from the previous band end up to this band's end are scaled
 * by the band's selected divisor and the frame scale. Samples past the
 * last band end are zeroed. Returns 1.
 */
s32 dequantize_spectrum(f32 *out, SpectrumFrame *frame) {
    s16 band;
    s16 j;
    s16 start;
    s16 *samples;
    f32 scale;
    u16 *bandEnds;
    f32 *divisors;

    start = 0;
    samples = frame->samples;
    band = 0;
    bandEnds = gMdctBandEnds;
    divisors = gMdctBandDivisors;
    scale = *(f32 *)0x102874;
    do {
        j = start;
        while (j < bandEnds[band]) {
            out[j] = (f32)samples[j] / divisors[frame->selectors[band]] * scale;
            j++;
        }
        start = bandEnds[band];
        band++;
    } while (band < 0x10);
    for (band = gMdctBandEnds[15]; band < 0x100; band++) {
        out[band] = 0.0f;
    }
    return 1;
}
