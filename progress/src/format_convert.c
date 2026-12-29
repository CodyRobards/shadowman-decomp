#define VA4(ap) ({ s32 _a = (*(ap) + 3) & ~3; *(ap) = _a + 4; (void *)(unsigned long)_a; })
#define VA8(ap) ({ s32 _a = (*(ap) + 7) & ~7; *(ap) = _a + 8; (void *)(unsigned long)_a; })
#define LL(p) (*(s64 *)&(p)->unk_00)

/**
 * Handles one printf conversion specifier for vformat: it pulls the next vararg for %c %d %x %e %n %p
 * %s and %%, records the sign, digits or string in the field state's three output segments (n0/n1/n2
 * together with their zero pads), and leaves the numeric cases to format_number, which applies
 * precision and width padding. vformat calls it with the field state, a pointer to the vararg cursor,
 * the specifier character and the destination buffer.
 */
void format_convert(S_func_80118D24_arg0 *st, s32 *args, u8 spec, u8 *out)
{
    static void *cases[] = {
        &&case_c, &&case_d, &&case_x, &&case_e, &&case_n, &&case_p, &&case_s, &&case_percent, &&case_default
    };

    st->unk_0C = st->unk_10 = st->unk_14 = st->unk_18 = st->unk_1C = st->unk_20 = 0;

    if ((u32)(spec - '%') >= 'x' - '%' + 1) {
        goto case_default;
    }
    goto *jtbl_1026B8[spec - '%'];

    case_c:
        out[st->unk_0C++] = *(u8 *)(VA4(args) + 3);
        return;
    case_d:
        if (st->unk_34 == 'l') {
            LL(st) = *(s32 *)VA4(args);
        } else if (st->unk_34 == 'L') {
            LL(st) = *(s64 *)VA8(args);
        } else {
            LL(st) = *(s32 *)VA4(args);
        }
        if (st->unk_34 == 'h') {
            LL(st) = (s16)LL(st);
        }
        if (LL(st) < 0) {
            out[st->unk_0C++] = '-';
        } else if (st->unk_30 & 2) {
            out[st->unk_0C++] = '+';
        } else if (st->unk_30 & 1) {
            out[st->unk_0C++] = ' ';
        }
        st->unk_08 = &out[st->unk_0C];
        format_number(st, spec);
        return;
    case_x:
        if (st->unk_34 == 'l') {
            LL(st) = *(s32 *)VA4(args);
        } else if (st->unk_34 == 'L') {
            LL(st) = *(s64 *)VA8(args);
        } else {
            LL(st) = *(s32 *)VA4(args);
        }
        if (st->unk_34 == 'h') {
            LL(st) = (u16)LL(st);
        } else if (st->unk_34 == 0) {
            LL(st) = (u32)LL(st);
        }
        if (st->unk_30 & 8) {
            out[st->unk_0C++] = '0';
            if (spec == 'x' || spec == 'X') {
                out[st->unk_0C++] = spec;
            }
        }
        st->unk_08 = &out[st->unk_0C];
        format_number(st, spec);
        return;
    case_e:
        *(f64 *)&st->unk_00 = *(f64 *)VA8(args);
        if (*(u16 *)&st->unk_00 & 0x8000) {
            out[st->unk_0C++] = '-';
        } else if (st->unk_30 & 2) {
            out[st->unk_0C++] = '+';
        } else if (st->unk_30 & 1) {
            out[st->unk_0C++] = ' ';
        }
        st->unk_08 = &out[st->unk_0C];
        format_float_stub(st, spec);
        return;
    case_n:
        if (st->unk_34 == 'h') {
            **(s16 **)VA4(args) = st->unk_2C;
        } else if (st->unk_34 == 'l') {
            **(s32 **)VA4(args) = st->unk_2C;
        } else if (st->unk_34 == 'L') {
            **(s64 **)VA4(args) = (u32)st->unk_2C;
        } else {
            **(s32 **)VA4(args) = st->unk_2C;
        }
        return;
    case_p:
        LL(st) = (s32)(long)*(void **)VA4(args);
        st->unk_08 = &out[st->unk_0C];
        format_number(st, 'x');
        return;
    case_s:
        st->unk_08 = *(u8 **)VA4(args);
        st->unk_14 = str_len(st->unk_08);
        if (st->unk_24 >= 0 && st->unk_14 > st->unk_24) {
            st->unk_14 = st->unk_24;
        }
        return;
    case_percent:
        out[st->unk_0C++] = '%';
        return;
    case_default:
        out[st->unk_0C++] = spec;
}
