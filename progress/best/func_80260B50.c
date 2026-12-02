s32 *func_801043F8();
s32 func_8011BA20();
void *func_80233CD8();
extern s32 *D_80030C54;
extern s32 D_8005E9D4;
extern s32 D_8005EA14;

s32 *func_80260B50(void) {
    s32 n;
    s32 i;
    s32 j;
    s32 k;
    s32 cnt;
    s32 found;
    char *base;
    char *out;
    void *rec;
    void *tbl;

    if (D_80030C54 == NULL) {
        k = 0;
        n = D_8005E9D4 + 1;
        base = (char *)func_801043F8(n << 5, 2, 0);
        D_80030C54 = (s32 *)base;
        if (n > 0) {
            do {
                rec = func_80233CD8(D_8005EA14, k);
                if (rec != NULL) {
                    tbl = *(void **)((char *)rec + 0x6C);
                    func_8011BA20(base, -1, 0x20);
                    if (tbl != NULL) {
                        cnt = 0;
                        j = 0;
                        if (*(s16 *)((char *)tbl + 0x22) > 0) {
                            i = 0;
                            out = base;
                            do {
                                s16 *e = (s16 *)(i + *(s32 *)((char *)tbl + 0xC));
                                if (e[0] == 0) {
                                    s32 f = 0;
                                    s32 q = 0;
                                    if (cnt > 0) {
                                        char *p = base;
                                        do {
                                            if (*(s32 *)p == e[1]) {
                                                f = 1;
                                            }
                                            q += 1;
                                            p += 4;
                                        } while (q < cnt);
                                    }
                                    if (f == 0) {
                                        s16 v = *(s16 *)(i + *(s32 *)((char *)tbl + 0xC) + 2);
                                        if (v < n) {
                                            *(s32 *)out = v;
                                            out += 4;
                                            cnt += 1;
                                        }
                                    }
                                }
                                j += 1;
                                i += 0x1C;
                            } while (j < *(s16 *)((char *)tbl + 0x22));
                        }
                    }
                }
                k += 1;
                base += 0x20;
            } while (k < n);
        }
    }
    return D_80030C54;
}
