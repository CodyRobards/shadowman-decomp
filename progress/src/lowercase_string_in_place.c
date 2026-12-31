/* machine draft (m2c) for sn-n64-281 -G0 -mips3 -O2 -mgas -meb -mcpu=VR4300 -mhard-float -mfp64, tried by autopilot */
/**
 * Lowercases a NUL-terminated string in place: every 'A'..'Z' byte is turned into its lowercase
 * counterpart (+0x20). Returns the original string pointer. Used by resolve_name_id and
 * load_sound_by_name to normalise names before lookup.
 */
u8 *lowercase_string_in_place(u8 *str) {
    u8 *p;
    u8 ch;

    p = str;
    if (*str != 0) {
        do {
            ch = *p;
            if ((u32) (ch - 0x41) < 0x1AU) {
                *p = ch + 0x20;
            }
            p += 1;
        } while (*p != 0);
    }
    return str;
}
