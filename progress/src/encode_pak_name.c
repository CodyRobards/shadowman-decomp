extern void setMem(char *, int, int);
extern char encode_pak_char(int);

void encode_pak_name(unsigned char *arg0, char *arg1) {
    unsigned char c;
    setMem(arg1, 0, 0x10);
    while ((c = *arg0++) != 0) {
        *arg1++ = encode_pak_char(c);
    }
    *arg1 = 0;
}

