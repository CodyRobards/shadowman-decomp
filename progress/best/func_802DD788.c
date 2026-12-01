s32 func_802DE974(void *, void *, unsigned int, s32);

s32 func_802DD788(void *arg0, s32 arg1, void *arg2) {
    unsigned char i = 0;
    s32 count = 0;
    s32 start;
    s32 k;
    unsigned short *p;
    unsigned int sh;
    unsigned int val;
    unsigned int hi;
    unsigned int base;
    unsigned int temp;
    unsigned int temp2;

    temp = (unsigned int)((s32)arg1 >> 16);
    sh = temp;
    temp2 = (sh & 0xFF) >> 2;
    val = sh & 0xFFFF;
    hi = val >> 8;
    base = temp2 + ((hi & 7) << 5);

    if (*(unsigned char *)((unsigned char *)arg0 + 0x64) == 0) {
        return count;
    }
    loop_goto_1:
    if (1)
    {
        start = 1;
        if (i == 0) {
            start = *(s32 *)((unsigned char *)arg0 + 0x60);
        }
        if (i == hi || ((((unsigned char *)arg2)[base + 0x101] >> (i & 7)) & 1)) {
            if (i != ((unsigned char *)arg2)[0x100]) {
                k = func_802DE974(arg0, arg2, 0, i);
                if (k != 0 && k != 3) {
                    return k;
                }
                ((unsigned char *)arg2)[0x100] = i;
            }
            if (count >= 2) {
                return 2;
            }
            k = start;
            do { p = (unsigned short *)((unsigned char *)arg2 + k * 2);
            while (k < 0x80 && count < 2) {
                if (*p == val) {
                    count++;
                }
                p++;
                k++;
            }
            i++;
            if (count >= 2) {
                return 2;
            } } while (0);
        } else {
            i++;
        }
        if (!(i < ((unsigned char *)arg0)[0x64])) {
            goto loop_goto_end_1;
        }
        goto loop_goto_1;
    }
    loop_goto_end_1:;
    return count;
}
