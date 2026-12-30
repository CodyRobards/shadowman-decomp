typedef struct { f32 re; f32 im; } Complex;
typedef struct {
    f32 *w1;
    f32 *w2;
    s32 *perm;
    s32 n;
} FftTables;

extern s16 gMdctTablesReady;
extern f32 gMdctCosTable[];
extern f32 gMdctSinTable[];
extern f32 gMdctPostTableA[];
extern f32 gMdctPostTableB[];
extern f32 gMdctOverlapState[];
extern FftTables *gFftTables;
void init_imdct_tables(void);
FftTables *build_fft_tables(s32);
s32 dequantize_spectrum(f32 *out, s16 *arg1);
void fft_transform(f32 *d, s32 n, s32 scale, f32 *w1, f32 *w2, s32 *perm);

static inline void reorder(Complex *dst, f32 *src)
{
    s16 i;

    for (i = 0; i < 0x80; i++) {
        dst[i].re = src[i * 2];
        dst[i].im = src[0xFF - i * 2];
    }
}

static inline void twiddle(Complex *d, f32 *c, f32 *s)
{
    s16 i;
    f32 re, im;

    for (i = 0; i < 0x80; i++) {
        re = d[i].re * c[i] - d[i].im * s[i];
        im = d[i].re * s[i] + d[i].im * c[i];
        d[i].re = re;
        d[i].im = im;
    }
}

static inline s16 clip(f32 v)
{
    f32 r;
    if (v >= 0.0f) {
        r = v + 0.5f;
        if (r > 32767.0f) r = 32767.0f;
    } else {
        r = v - 0.5f;
        if (r < -32768.0f) r = -32768.0f;
    }
    return r;
}
/**
 * Decodes one audio frame: lazily builds the IMDCT/FFT tables, dequantizes the spectrum from the
 * frame, runs reorder/twiddle/FFT/twiddle, then overlap-adds with the saved previous frame and clips
 * to s16 samples.
 */
void decode_audio_imdct(s16 *out, u8 *in)
{
    f32 tmp[256];
    f32 buf[256];
    f32 imdctGain;
    f32 tr, ti;
    s16 i;

    if (gMdctTablesReady == 0) {
        init_imdct_tables();
        gFftTables = build_fft_tables(0x80);
        gMdctTablesReady = 1;
    }
    imdctGain = 23170.475f;
    dequantize_spectrum(buf, (s16 *)(in + 0x18));
    reorder((Complex *)tmp, buf);
    twiddle((Complex *)tmp, gMdctCosTable, gMdctSinTable);
    {
        f32 *work = tmp;

        fft_transform(work, gFftTables->n, -1, gFftTables->w1, gFftTables->w2, gFftTables->perm);
        twiddle((Complex *)tmp, gMdctPostTableA, gMdctPostTableB);
    }
    for (i = 0; i < 0x80; i++) {
        tr = gMdctOverlapState[i] * gMdctCosTable[i] + tmp[i * 2 + 1] * gMdctSinTable[i];
        ti = gMdctOverlapState[i] * gMdctSinTable[i] - tmp[i * 2 + 1] * gMdctCosTable[i];
        gMdctOverlapState[i] = tmp[i * 2];
        out[i * 2] = clip(imdctGain * tr);
        out[0xFF - i * 2] = clip(imdctGain * ti);
    }
}
