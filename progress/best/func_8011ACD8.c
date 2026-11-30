void func_8011ACD8(f32 *d, s32 n, s32 scale, f32 *w1, f32 *w2, s32 *perm) {
    s32 i, k, I, t4, t5, t6, t7, N2;
    f32 c1, ss, cre, cim, tr, ti, sc;
    f32 tmp;

    for (i = 0; i < n; i++) {
        if (i < perm[i]) {
            d[perm[i] * 2] = d[i * 2];
            tmp = d[perm[i] * 2];
            d[i * 2] = tmp;
            d[perm[i] * 2 + 1] = d[i * 2 + 1];
            d[i * 2 + 1] = d[perm[i] * 2 + 1];
        }
    }

    t6 = 2;
    t7 = 1;
    t5 = n >> 1;
    N2 = n * 2;
    do { sc = (f32)scale;
    if (t5 > 0) {
        do {
            for (k = 0; k < t7; k++) {
                do { c1 = w1[k * t5];
                ss = sc * w2[k * t5];
                t4 = t6 * 2;
                for (I = 2 * k; I < N2; I += t4) {
                    do { tmp = d[I];
                    cre = d[I + t6];
                    cim = d[I + t6 + 1];
                    tr = c1 * cre - ss * cim;
                    ti = c1 * cim + ss * cre;
                    d[I + t6] = tmp - tr;
                    cim = d[I + 1];
                    d[I + t6 + 1] = cim - ti; } while (0);
                    d[I] = tmp + tr;
                    d[I + 1] = cim + ti;
                } } while (0);
            }
            t5 >>= 1;
            t7 *= 2;
            t6 *= 2;
        } while (t5 > 0);
    } } while (0);
}
