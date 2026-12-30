extern u8 fmt_digits_lower[];
extern u8 fmt_digits_upper[];
u64 func_8011DB50(u64, u64);
u64 divide64(u64, u64);
s64 signed_divide64(s64, s64);
s64 signed_remainder64(s64, s64);
void *memcpy(void *, const void *, unsigned int);

typedef struct {
    s64 quot;
    s64 rem;
} LLDiv;

#define LL(p) (*(s64 *)&(p)->unk_00)

void format_number(S_func_80118D24_arg0 *px, u8 code)
{
    u8 ac[0x18];
    u8 *digs;
    u32 base;
    s32 i;
    u64 ulval;

    digs = (code == 'X') ? fmt_digits_upper : fmt_digits_lower;
    base = (code == 'o') ? 8 : ((code != 'x' && code != 'X') ? 10 : 16);
    i = 0x18;
    ulval = LL(px);
    if ((code == 'd' || code == 'i') && LL(px) < 0) {
        ulval = -ulval;
    }
    if (ulval != 0 || px->unk_24 != 0) {
        u8 *p = &ac[--i];

        *p = digs[ulval % base];
    }
    LL(px) = divide64(ulval, base);
    while (0 < LL(px) && 0 < i) {
        LLDiv qr;
        s64 denom = base;
        s64 num = LL(px);

        qr.quot = signed_divide64(num, denom);
        qr.rem = signed_remainder64(num, denom);
        LL(px) = qr.quot;
        ac[--i] = digs[(u32)qr.rem];
    }
    px->unk_14 = 0x18 - i;
    memcpy(px->unk_08, &ac[i], px->unk_14);
    if (px->unk_14 < px->unk_24) {
        px->unk_10 = px->unk_24 - px->unk_14;
    }
    if (px->unk_24 < 0 && (px->unk_30 & 0x14) == 0x10) {
        if ((i = px->unk_28 - px->unk_0C - px->unk_10 - px->unk_14) > 0) {
            px->unk_10 += i;
        }
    }
}
