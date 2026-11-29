extern s32 D_80036E30;
s32 func_802BA1A0(s32 arg0) {
    s32 *p = &D_80036E30;
    s32 result = -1;
    if (*p != -1) {
        do {
            if (*p == arg0) {
                result = p[1];
                return result;
            }
            p += 6;
        } while (*p != -1);
    }
    return result;
}
