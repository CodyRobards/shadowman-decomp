#include "common.h"

typedef struct { f32 re; f32 im; } Complex;
typedef struct {
    f32 *w1;
    f32 *w2;
    s32 *perm;
    s32 n;
} FftTables;

extern s16 D_80028830;
extern f32 D_800506D0[];
extern f32 D_800508D0[];
extern f32 D_80050AD0[];
extern f32 D_80050CD0[];
extern f32 D_80050ED0[];
extern FftTables *D_800510D0;
void func_8011A8C4(void);
FftTables *func_8011AA2C(s32);
s32 func_8011ABB4(f32 *out, s16 *arg1);
void func_8011ACD8(f32 *d, s32 n, s32 scale, f32 *w1, f32 *w2, s32 *perm);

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
void func_8011AE5C(s16 *out, u8 *in)
{
    f32 tmp[256];
    f32 buf[256];
    f32 gain;
    f32 tr, ti;
    s16 i;

    if (D_80028830 == 0) {
        func_8011A8C4();
        D_800510D0 = func_8011AA2C(0x80);
        D_80028830 = 1;
    }
    gain = 23170.475f;
    func_8011ABB4(buf, (s16 *)(in + 0x18));
    reorder((Complex *)tmp, buf);
    twiddle((Complex *)tmp, D_800506D0, D_800508D0);
    {
        f32 *work = tmp;

        func_8011ACD8(work, D_800510D0->n, -1, D_800510D0->w1, D_800510D0->w2, D_800510D0->perm);
        twiddle((Complex *)tmp, D_80050AD0, D_80050CD0);
    }
    for (i = 0; i < 0x80; i++) {
        tr = D_80050ED0[i] * D_800506D0[i] + tmp[i * 2 + 1] * D_800508D0[i];
        ti = D_80050ED0[i] * D_800508D0[i] - tmp[i * 2 + 1] * D_800506D0[i];
        D_80050ED0[i] = tmp[i * 2];
        out[i * 2] = clip(gain * tr);
        out[0xFF - i * 2] = clip(gain * ti);
    }
}
