extern unsigned char D_102C00[];

#define CLZ(count, x) do { \
    u32 __xr = (u32)(x); \
    u32 __a; \
    if (!(0xffffU < __xr)) { \
        __a = (__xr >= 0x100U) << 3; \
    } else { \
        if (!(0xffffffU < __xr)) __a = 16; \
        else __a = 24; \
    } \
    (count) = 32 - (D_102C00[__xr >> __a] + __a); \
} while (0)

#define UDIV(q, r, n1, n0, d) { \
    u32 __d1 = (u32)(d) >> 16; \
    u32 __d0 = (u32)(d) & 0xffffU; \
    u32 __q1 = (u32)(n1) / __d1; \
    u32 __r1 = (u32)(n1) % __d1; \
    u32 __m = __q1 * __d0; \
    u32 __q0, __r0; \
    __r1 = (__r1 << 16) | ((u32)(n0) >> 16); \
    if (__r1 < __m) { \
        __q1--; __r1 += (u32)(d); \
        if (__r1 >= (u32)(d)) { \
            if (__r1 < __m) { __q1--; __r1 += (u32)(d); } \
        } \
    } \
    __r1 -= __m; \
    __q0 = __r1 / __d1; \
    __r0 = __r1 % __d1; \
    __m = __q0 * __d0; \
    __r0 = (__r0 << 16) | ((u32)(n0) & 0xffffU); \
    if (__r0 < __m) { \
        __q0--; __r0 += (u32)(d); \
        if (__r0 >= (u32)(d)) { \
            if (__r0 < __m) { __q0--; __r0 += (u32)(d); } \
        } \
    } \
    __r0 -= __m; \
    (q) = (__q1 << 16) | __q0; \
    (r) = __r0; \
}

typedef union { u64 ll; struct { u32 high; u32 low; } s; } DIu;

s64 func_8011CA54(s64 n, s64 d) {
    s32 sign;
    DIu nn, dd;
    u32 d1, d0, n1, n0;
    u32 q0, q1, b, bm;
    DIu ww;
    u32 temp;
    u32 n2;
    u32 n2_b2;
    u32 w0, w1;

    nn.ll = (u64)n;
    dd.ll = (u64)d;
    sign = 0;
    if ((s32)nn.s.high < 0) {
        sign = -1;
        w0 = -nn.s.low;
        w1 = -nn.s.high;
        nn.s.high = w1 - (w0 != 0);
        nn.s.low = w0;
    }
    if ((s32)dd.s.high < 0) {
        sign = ~sign;
        w0 = -dd.s.low;
        w1 = -dd.s.high;
        dd.s.high = w1 - (w0 != 0);
        dd.s.low = w0;
    }
    d0 = dd.s.low;
    n0 = nn.s.low;
    n1 = nn.s.high;
    d1 = dd.s.high;

    if (d1 == 0) {
        if (d0 > n1) {
            CLZ(bm, d0);
            if (bm != 0) {
                d0 = d0 << bm;
                n1 = (n1 << bm) | (n0 >> (32 - bm));
                n0 = n0 << bm;
            }
            do { UDIV(q0, n0, n1, n0, d0); } while (0);
            q1 = 0;
        } else {
            if (d0 == 0) d0 = 1 / d0;
            CLZ(bm, d0);
            if (bm == 0) {
                n1 -= d0;
                q1 = 1;
            } else {
                b = 32 - bm;
                d0 = d0 << bm;
                temp = (n1 << bm) | (n0 >> b);
                n2 = n1 >> b;
                n1 = temp;
                n0 = n0 << bm;
                do { UDIV(q1, n1, n2, n1, d0); } while (0);
            }
            do { UDIV(q0, n0, n1, n0, d0); } while (0);
        }
        do { ww.s.low = q0; } while (0);
    } else {
        if (d1 > n1) {
            q0 = 0;
    q1 = 0;
    } else {
            CLZ(bm, d1);
            if (bm == 0) {
                if (n1 > d1 || n0 >= d0) {
                    q0 = 1;
                    n1 -= d1;
                    n0 -= d0;
                } else {
                    q0 = 0;
                }
            } else {
                u64 prod;
                b = 32 - bm;
                d1 = (d1 << bm) | (d0 >> b);
                d0 = d0 << bm;
                n2 = n1 >> b;
                n1 = (n1 << bm) | (n0 >> b);
                n0 = n0 << bm;
                do { UDIV(q0, n1, n2, n1, d1); } while (0);
                {
                    DIu product;
                    do { do { product.ll = (u64)q0 * (u64)d0; } while (0); } while (0);
                    n2_b2 = product.s.high;
                    d1 = product.s.low;
                }
                if (n2_b2 > n1 || (n2_b2 == n1 && d1 > n0)) {
                    q0--;
                }
            }
    q1 = 0;
    }
        do { ww.s.low = q0; } while (0);
    }
    ww.s.high = q1;
    {
        DIu result;
        result.ll = ww.ll;
        if (sign != 0) {
            result.ll = -result.ll;
        }
        return (s64)result.ll;
    }
}
