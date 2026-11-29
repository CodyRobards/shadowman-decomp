s16 func_80221120(u8 *arg0, s32 arg1, u8 *arg2) {
    s32 sum = 0;
    s32 c;
    int temp;
    while (arg1-- != 0) {
        c = *arg2++;
        c &= 0xFF;
        if (c == 0) return (s16)sum;
        if (c == 10) break;
        temp = arg0[c - 0x1F] + 1;
        sum += temp;
        arg1--;
    }
    return (s16)sum;
}
