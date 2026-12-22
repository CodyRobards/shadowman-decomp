#include "decompdecomp_sync_bb8914b4f8c379155ec2.h"
#line 1 "func.c"
u8 *func_80118778(u8 *, s32);
extern u8 D_102690[];
extern s32 D_102698[];
extern u8 D_1026B0[];
extern u8 D_80028620[];
extern u8 D_80028644[];

#define ISDIGIT(c) ((u32)((c) - '0') < 10)
#define ATOI(i,a) for(i=0; ISDIGIT(*(volatile u8 *)a); ++a) { if(i<999) i = i*10 + *a - 48; }
#define PUT(s, n) if (0 < (n)) { if ((arg = (*pfn)(arg, s, n)) != 0) x.unk_2C += (n); else return x.unk_2C; }
#define PAD(s, n) if (0 < (n)) { s32 i, j = (n); for (; 0 < j; j -= i) { i = 32 < (u32)j ? 32 : j; PUT(s, i); } }

s32 func_801187E0(s32 (*pfn)(s32, u8 *, s32), s32 arg, u8 *fmt, s32 args) {
    u8 *__base_D_102690;
    S_func_80118D24_arg0 x;
    u8 ac[32];
    u8 *s;
    s32 c;
    u8 *t;
    s32 *table;

    x.unk_2C = 0;
    for (;;) {
        s = fmt;
        for (c = *s; c != 0 && c != '%';) {
            c = *++s;
        }
        do { PUT(fmt, s - fmt); } while (0);
        if (c == 0) {
            return x.unk_2C;
        }
        fmt = ++s;
        x.unk_30 = 0;
        __base_D_102690 = D_102690;
        table = D_102698;
        for (; (t = func_80118778(__base_D_102690, *s)) != 0; s++) {
            x.unk_30 |= table[t - __base_D_102690];
        }
        if (*s == '*') {
            s32 *p = (s32 *)((args + 3) & ~3);
            { s32 value = *p;
            args = (s32)(p + 1);
            x.unk_28 = value; }
            if (x.unk_28 < 0) {
                x.unk_28 = -x.unk_28;
                x.unk_30 |= 4;
            }
            s++;
        } else {
            ATOI(x.unk_28, s);
        }
        if (*s != '.') {
            x.unk_24 = -1;
        } else if (*++s == '*') {
            s32 *p;
            ++s;
            p = (s32 *)((args + 3) & ~3); do { } while (0);
            { s32 value = *p;
            args = (s32)(p + 1);
            x.unk_24 = value; }
        } else {
            ATOI(x.unk_24, s);
        }
        x.unk_34 = func_80118778(D_1026B0, *s) ? *s++ : 0;
        if (x.unk_34 == 'l' && *s == 'l') {
            x.unk_34 = 'L';
            ++s;
        }
        func_80118D24(&x, &args, *s, ac);
        x.unk_28 -= x.unk_0C + x.unk_10 + x.unk_14 + x.unk_18 + x.unk_1C + x.unk_20;
        if (!(x.unk_30 & 4)) {
            PAD(D_80028620, x.unk_28);
        }
        PUT(ac, x.unk_0C);
        PAD(D_80028644, x.unk_10);
        PUT(x.unk_08, x.unk_14);
        PAD(D_80028644, x.unk_18);
        PUT(x.unk_08 + x.unk_14, x.unk_1C);
        PAD(D_80028644, x.unk_20);
        if (x.unk_30 & 4) {
            PAD(D_80028620, x.unk_28);
        }
        fmt = s + 1;
    }
}


