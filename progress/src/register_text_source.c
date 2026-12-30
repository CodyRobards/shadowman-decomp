extern int gTextSources[];
int text_strcmp(int, int);

unsigned register_text_source(int arg0, int arg1) {
    unsigned r = 0;
    unsigned i = 0;
    int *p = gTextSources;
    do {
        if (text_strcmp(arg0, p[0]) == 0) {
            p[1] = arg1;
            r = 1;
        }
        i++;
        p += 2;
    } while (i < 0x4B && r == 0);
    return r;
}

