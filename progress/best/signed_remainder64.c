extern unsigned char D_102D00[];

#define CLZ(count, x) do { \
    u32 __xr = (u32)(x); \
    u32 __a; \
    if (!(0xffffU < __xr)) { \
        __a = (__xr >= 0x100U) << 3; \
    } else { \
        if (!(0xffffffU < __xr)) __a = 16; \
        else __a = 24; \
    } \
    (count) = 32 - (D_102D00[__xr >> __a] + __a); \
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

s64 signed_remainder64(s64 n, s64 d)
{
    DIu nn, dd, result;
    DIu *r;
    u32 d1, d0, n1, n0;
    u32 q, b, bm;
    u32 n2;
    u32 m1, m0;
    DIu product;
    u32 hi, lo;
    s32 negate = 0;

    nn.ll = n;
    dd.ll = d;
    if ((s32)nn.s.high < 0) {
        negate = -1;
        lo = -nn.s.low;
        hi = -nn.s.high - (lo != 0);
        nn.s.high = hi;
        nn.s.low = lo;
    }
    if ((s32)dd.s.high < 0) {
        lo = -dd.s.low;
        hi = -dd.s.high - (lo != 0);
        dd.s.high = hi;
        dd.s.low = lo;
    }
    d0 = dd.s.low;
    n0 = nn.s.low;
    n1 = nn.s.high;
    d1 = dd.s.high;
    r = &result;

    if (d1 == 0) {
        if (n1 < d0) {
            CLZ(bm, d0);
            if (bm != 0) {
                d0 <<= bm;
                n1 = (n1 << bm) | (n0 >> (32 - bm));
                n0 <<= bm;
            }
        } else {
            if (d0 == 0) d0 = 1 / d1;
            CLZ(bm, d0);
            b = 32 - bm;
            if (bm == 0) {
                n1 -= d0;
            } else {
                d0 <<= bm;
                n2 = n1 >> b;
                n1 = (n1 << bm) | (n0 >> b);
                n0 <<= bm;
                do { UDIV(q, n1, n2, n1, d0); } while (0);
            }
        }
        do { UDIV(q, n0, n1, n0, d0); } while (0);
        if (r != NULL) {
            r->s.high = 0;
            r->s.low = n0 >> bm;
        }
    } else if (n1 < d1) {
        if (r != NULL) {
            r->s.high = n1;
            r->s.low = n0;
        }
    } else {
        CLZ(bm, d1);
        b = 32 - bm;
        if (bm == 0) {
            if (n1 > d1 || n0 >= d0) {
                u32 lo2 = n0 - d0;
                n1 = n1 - d1 - (n0 < lo2);
                n0 = lo2;
            }
            if (r != NULL) {
                r->s.high = n1;
                r->s.low = n0;
            }
        } else {
            d1 = (d1 << bm) | (d0 >> b);
            d0 <<= bm;
            n2 = n1 >> b;
            n1 = (n1 << bm) | (n0 >> b);
            n0 <<= bm;
            do { UDIV(q, n1, n2, n1, d1); } while (0);
            product.ll = (u64)q * d0;
            m1 = product.s.high;
            m0 = product.s.low;
            if (m1 > n1 || (m1 == n1 && m0 > n0)) {
                u32 lo3 = m0 - d0;
                m1 = m1 - d1 - (m0 < lo3);
                m0 = lo3;
            }
            if (r != NULL) {
                u32 lo4 = n0 - m0;
                n1 = n1 - m1 - (n0 < lo4);
                r->s.high = n1 >> bm;
                r->s.low = (n1 << b) | (lo4 >> bm);
            }
        }
    }
    if (negate != 0) {
        result.ll = -result.ll;
    }
    return result.ll;
}
