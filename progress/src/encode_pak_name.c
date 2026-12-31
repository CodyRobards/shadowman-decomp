extern void set_mem(char *, int, int);
extern char encode_pak_char(int);

/**
 * Encodes a NUL-terminated save-file name into the N64 Pak character set: zeroes the 16-byte
 * destination with set_mem, replaces each source character with encode_pak_char's Pak code, and
 * NUL-terminates the result. Used by request_save_by_name_and_report_result.
 */
void encode_pak_name(unsigned char *arg0, char *arg1) {
    unsigned char c;
    set_mem(arg1, 0, 0x10);
    while ((c = *arg0++) != 0) {
        *arg1++ = encode_pak_char(c);
    }
    *arg1 = 0;
}

