extern s32 D_80036E30;
s32 func_802BA1A0(s32 arg0) {
    s32 first = D_80036E30;
    if (first != -1) {
        volatile s32 *p = &D_80036E30;
        do {
            if (*p == arg0)
                return p[1];
            p += 6;
        } while (*p != -1);
    }
    return -1;
}
