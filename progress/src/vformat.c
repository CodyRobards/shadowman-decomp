typedef struct { union { s64 ll; f64 ld; } v; u8 *s; s32 n0; s32 nz0; s32 n1; s32 nz1; s32 n2; s32 nz2; s32 prec; s32 width; s32 nchar; u32 flags; u8 qual; } Pft;
extern const u8 fmt_flag_chars[];
extern const s32 fmt_flag_bits[];
extern const u8 fmt_qual_chars[];
extern u8 fmt_pad_spaces[];
extern u8 fmt_pad_zeros[];
u8 *str_chr(const u8 *, s32);

#define ATOI(i, a) for (i = 0; *a >= '0' && *a <= '9'; a++) if (i < 999) i = i * 10 + *a - '0';
#define PUT(p, n) if (0 < (n)) { if ((arg = (*prout)(arg, p, n)) != 0) st.nchar += (n); else return st.nchar; }
#define PAD(m, n) if (0 < (n)) { s32 i, j = (n); for (; 0 < j; j -= i) { i = 32U < j ? 32U : j; PUT(m, i); } }
#define ARG(ap) (ap = (u8 *) ((((unsigned long) ap + 3) & ~3UL) + 4), ((s32 *) ap)[-1])

/**
 * Formats a printf-style format string into the caller's buffer.
 * Copies literal runs of text through the prout callback, parses each % specifier
 * (flags, width, precision and length qualifier), lets format_convert render the
 * field into 'field', then pads it out to width and precision. Returns the total
 * number of characters written, or the running count if prout fails.
 */
s32 vformat(u8 *(*prout)(u8 *, const u8 *, s32), u8 *arg, const u8 *fmt, u8 *args) {
    Pft st;

    st.nchar = 0;
    while (1) {
        const u8 *p;
        s32 ch;
        const u8 *flagp;
        u8 field[32];

        p = fmt;
        for (ch = *p; ch != 0 && ch != '%';) {
            ch = *++p;
        }
        PUT(fmt, p - fmt);
        if (ch == 0) {
            return st.nchar;
        }
        p++;
        st.flags = 0;
        for (; (flagp = str_chr(fmt_flag_chars, *p)) != 0; p++) {
            st.flags |= fmt_flag_bits[flagp - fmt_flag_chars];
        }
        if (*p == '*') {
            st.width = ARG(args);
            if (st.width < 0) {
                st.width = -st.width;
                st.flags |= 4;
            }
            p++;
        } else {
            ATOI(st.width, p);
        }
        if (*p != '.') {
            st.prec = -1;
        } else if (*++p == '*') {
            st.prec = ARG(args);
            p++;
        } else {
            ATOI(st.prec, p);
        }
        st.qual = str_chr(fmt_qual_chars, *p) ? *p++ : 0;
        if (st.qual == 'l' && *p == 'l') {
            st.qual = 'L';
            p++;
        }
        format_convert((S_func_80118D24_arg0 *) &st, (s32 *) &args, *p, field);
        st.width -= st.n0 + st.nz0 + st.n1 + st.nz1 + st.n2 + st.nz2;
        if (!(st.flags & 4)) {
            PAD(fmt_pad_spaces, st.width);
        }
        PUT(field, st.n0);
        PAD(fmt_pad_zeros, st.nz0);
        PUT(st.s, st.n1);
        PAD(fmt_pad_zeros, st.nz1);
        PUT(st.s + st.n1, st.n2);
        PAD(fmt_pad_zeros, st.nz2);
        if (st.flags & 4) {
            PAD(fmt_pad_spaces, st.width);
        }
        fmt = p + 1;
    }
}
