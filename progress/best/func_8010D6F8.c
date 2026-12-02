extern int func_80113AD0(void);
extern int func_8010B530(float, float, float);
extern int func_8010D958(void);
extern unsigned char *D_8007AFF8;
extern unsigned char *D_8006A4FC;

#define ELEM(e) ( (*(float *)((e) + 4)) * (*(float *)((e) + 4)) <= *(float *)(D_8007AFF8 + 0x80) \
    && *(float *)(D_8007AFF8 + 0x80) <= (*(float *)((e) + 8)) * (*(float *)((e) + 8)) \
    && (float)((e)[0xD]) <= fs0 && fs0 <= (float)((e)[0xE]) \
    && (func_8010B530(*(float *)(D_8006A4FC + 0x1C), (float)*(unsigned short *)((e) + 0x10), (float)*(unsigned short *)((e) + 0x12)) & 0xFF) )

int func_8010D6F8(unsigned char *arg0, unsigned char **arr, unsigned int n) {
    float fs0;
    unsigned int start;
    unsigned int i;
    unsigned char **p;
    unsigned char *e;

    fs0 = (float)*(short *)(D_8007AFF8 + 0x5A) * *(float *)0x102040 / (float)*(short *)(D_8007AFF8 + 0x9E);
    do { do { do { do { start = (unsigned int)func_80113AD0() % n; } while (0); } while (0); } while (0); } while (0);
    if (start < n) {
        for (i = start, p = arr + start; i < n; i++, p++) {
            e = *p;
            if (arg0[1] == 0 && e[0xC] == 0) {
                continue;
            }
            if (ELEM(e)) {
                return func_8010D958();
            }
        }
    }
    if (start != 0) {
        p = arr + start;
        do {
            e = *(p - 1);
            p--;
            if (arg0[1] != 0 || e[0xC] != 0) {
                if (ELEM(e)) {
                    return func_8010D958();
                }
            }
        } while (p != arr);
    }
    return 0;
}
