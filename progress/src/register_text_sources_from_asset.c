extern u8 *load_archive_entry(s32, s16);
extern s32 text_strcmp(u8 *, u8 *);
extern s32 text_delimiter_code(u8);
extern void register_text_source(u8 *, u8 *);
extern u8 D_21B19C[];

void register_text_sources_from_asset(s32 arg0, s16 arg1) {
    u8 buf[0x50];
    u8 *s;
    s32 done;
    s32 n;

    u8 *r;

    r = load_archive_entry(arg0, arg1);
    if (r != 0) {
        s = r;
        done = 0;
        do {
            while (*s++ != '<') {
            }
            n = 0;
            while (*s != '>' && n < 0x50) {
                buf[n++] = *s++;
            }
            buf[n] = 0;
            if (text_strcmp(buf, D_21B19C) == 0) {
                done = 1;
            } else {
                while (*s++ != '\n') {
                }
                while (text_delimiter_code(*s) != 0) {
                    s++;
                }
                register_text_source(buf, s);
            }
        } while (done == 0);
    }
}

