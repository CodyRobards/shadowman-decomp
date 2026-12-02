s32 func_802DE974(void *, void *, s32, s32);

s32 func_802DD788(u8 *arg0, s32 arg1, u8 *arg2) {
    s32 count;
    u8 i;
    s32 k;
    s32 r;
    s32 start;
    s32 slot;

    arg1 >>= 16;
    count = 0;
    i = 0;
    slot = ((u32)(arg1 & 0xFF) >> 2) + (((((u32)arg1 & 0xFFFF) >> 8) & 7) << 5);

    for (; i < arg0[0x64]; i++) {
        start = 1;
        if (i == 0) {
            start = *(s32 *)(arg0 + 0x60);
        }
        if (i == (((u32)arg1 & 0xFFFF) >> 8) || (((arg2 + slot)[0x101] >> (i & 7)) & 1)) {
            if (i != arg2[0x100]) {
                r = func_802DE974(arg0, arg2, 0, i);
                if (r != 0 && r != 3) {
                    return r;
                }
                arg2[0x100] = i;
            }
            for (k = start; count < 2 && k < 0x80; k++) {
                if (((u16 *)arg2)[k] == (arg1 & 0xFFFF)) {
                    count++;
                }
            }
            if (count >= 2) {
                return 2;
            }
        }
    }
    return count;
}
