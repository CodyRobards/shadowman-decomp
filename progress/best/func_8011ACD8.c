void func_8011ACD8(f32 *d, s32 n, s32 scale, f32 *w1, f32 *w2, s32 *perm) {
    s32 i, k, j, step, half, size, mul;
    f32 c, s, tr, ti, tmp;

    for (i = 0; i < n; i++) {
        if (i < perm[i]) {
            tr = d[i * 2];
            d[i * 2] = d[perm[i] * 2];
            d[perm[i] * 2] = tr;
            tr = d[i * 2 + 1];
            d[i * 2 + 1] = d[perm[i] * 2 + 1];
            d[perm[i] * 2 + 1] = tr;
        }
    }
    size = 2;
    mul = 1;
    half = n >> 1;
    n <<= 1;
    while (half > 0) {
        f32 *p1;
        f32 *p2;
        p1 = w1;
        do { p2 = w2; } while (0);
        k = 0;
        if (k < mul)
        {
        loop_0: {
            c = *p1;
            s = (f32)scale * *p2;
            step = size * 2;
            for (j = k * 2; j < n; j += step) {
                tr = c * d[j + size] - s * d[j + size + 1];
                ti = c * d[j + size + 1] + s * d[j + size];
                d[j + size] = d[j] - tr;
                d[j + size + 1] = d[j + 1] - ti;
                d[j] += tr;
                d[j + 1] += ti;
            }
        next_k:
          k++, p1 += half, p2 += half;
        } if (k < mul) { goto loop_0; }
        }
        half >>= 1;
        mul *= 2;
        size *= 2;
    }
}
