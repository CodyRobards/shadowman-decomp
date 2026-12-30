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
} DivModResult;

#define LL(p) (*(s64 *)&(p)->unk_00)
#define FMT(p) ((FormatState *)(p))

/**
 * Converts the integer held in the printf field state to digits in radix 8, 10 or 16, building them
 * in reverse in a scratch buffer and copying them into the state's main output segment (s/n1).
 * Records any leading zeros needed for the requested precision in nz0; when no precision was given
 * and the zero-pad flag is set without left-justification, the remaining field width is folded into
 * those leading zeros instead.
 */
void format_number(S_func_80118D24_arg0 *state, u8 spec)
{
    u8 digit_buf[0x18];
    u8 *digit_table;
    u32 radix;
    s32 digit_pos;
    u64 magnitude;

    digit_table = (spec == 'X') ? fmt_digits_upper : fmt_digits_lower;
    radix = (spec == 'o') ? 8 : ((spec != 'x' && spec != 'X') ? 10 : 16);
    digit_pos = 0x18;
    magnitude = LL(state);
    if ((spec == 'd' || spec == 'i') && LL(state) < 0) {
        magnitude = -magnitude;
    }
    if (magnitude != 0 || FMT(state)->prec != 0) {
        u8 *digit_ptr = &digit_buf[--digit_pos];

        *digit_ptr = digit_table[magnitude % radix];
    }
    LL(state) = divide64(magnitude, radix);
    while (0 < LL(state) && 0 < digit_pos) {
        DivModResult quot_rem;
        s64 divisor = radix;
        s64 dividend = LL(state);

        quot_rem.quot = signed_divide64(dividend, divisor);
        quot_rem.rem = signed_remainder64(dividend, divisor);
        LL(state) = quot_rem.quot;
        digit_buf[--digit_pos] = digit_table[(u32)quot_rem.rem];
    }
    FMT(state)->n1 = 0x18 - digit_pos;
    memcpy(FMT(state)->s, &digit_buf[digit_pos], FMT(state)->n1);
    if (FMT(state)->n1 < FMT(state)->prec) {
        FMT(state)->nz0 = FMT(state)->prec - FMT(state)->n1;
    }
    if (FMT(state)->prec < 0 && (FMT(state)->flags & 0x14) == 0x10) {
        if ((digit_pos = FMT(state)->width - FMT(state)->n0 - FMT(state)->nz0 - FMT(state)->n1) > 0) {
            FMT(state)->nz0 += digit_pos;
        }
    }
}
