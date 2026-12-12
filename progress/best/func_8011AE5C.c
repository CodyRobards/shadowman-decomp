typedef struct {
    f32 *w1;
    f32 *w2;
    s32 *perm;
    s32 n;
} FftTables_8011AE5C;

extern s16 D_80028830;
extern f32 D_800506D0[];
extern f32 D_800508D0[];
extern f32 D_80050AD0[];
extern f32 D_80050CD0[];
extern f32 D_80050ED0[];
extern FftTables_8011AE5C *D_800510D0;
void func_8011A8C4(void);
FftTables_8011AE5C *func_8011AA2C(s32);
s32 func_8011ABB4(f32 *out, s16 *arg1);
void func_8011ACD8(f32 *d, s32 n, s32 scale, f32 *w1, f32 *w2, s32 *perm);

static inline f32 clip_8011AE5C(f32 v, f32 bias, f32 hi, f32 lo)
{
    f32 r;

    if (0.0f <= v) {
        r = v + bias;
        if (hi < r) {
            r = hi;
        }
    } else {
        r = v - bias;
        if (r < lo) {
            r = lo;
        }
    }
    return r;
}

void func_8011AE5C(s16 *out, u8 *in)
{
    f32 tmp[256];
    f32 buf[256];
    f32 gain;
    f32 *q;
    f32 x, y, a, b, c, v, w;
    f32 x2, y2, a2, b2;
    f32 x3, y3, a3, b3;
    f32 bias, hi, lo;
    s16 i;
    s16 i_b;
    s16 i_c;
    s16 i_d;

    s16 *init = (s16 *) 0x80028830;

    if (*init == 0) {
        func_8011A8C4();
        D_800510D0 = func_8011AA2C(0x80);
        *init = 1;
    }
    gain = *(f32 *)0x102878;
    func_8011ABB4(buf, (s16 *)(in + 0x18));
    q = tmp;
    for (i_b = 0; i_b < 0x80; i_b++) {
        q[0] = buf[i_b * 2];
        q[1] = buf[0xFF - i_b * 2];
        q += 2;
    }
    for (i_c = 0; i_c < 0x80; i_c++) {
        q = &tmp[i_c * 2];
        x2 = q[0];
        a2 = D_800506D0[i_c];
        y2 = q[1];
        b2 = D_800508D0[i_c];
        q[0] = x2 * a2 - y2 * b2;
        q[1] = x2 * b2 + y2 * a2;
    }
    {
    f32 *work = tmp;
    func_8011ACD8(work, D_800510D0->n, -1, D_800510D0->w1, D_800510D0->w2, D_800510D0->perm);
    for (i_d = 0; i_d < 0x80; i_d++) {
        q = &work[i_d * 2];
        x3 = q[0];
        a3 = D_80050AD0[i_d];
        y3 = q[1];
        b3 = D_80050CD0[i_d];
        q[0] = x3 * a3 - y3 * b3;
        q[1] = x3 * b3 + y3 * a3;
    }
    }
    bias = *(f32 *)0x10287C;
    hi = *(f32 *)0x102880;
    lo = *(f32 *)0x102884;
    for (i = 0; i < 0x80; i++) {
        a = D_80050ED0[i];
        b = D_800506D0[i];
        y = tmp[i * 2 + 1];
        c = D_800508D0[i];
        v = gain * (a * b + y * c);
        w = a * c - y * b;
        D_80050ED0[i] = tmp[i * 2];
        out[i * 2] = clip_8011AE5C(v, bias, hi, lo);
        out[0xFF - i * 2] = clip_8011AE5C(gain * w, bias, hi, lo);
    }
}

