s32 func_80103480(s32, s32, u32);
extern s32 D_8005979C;
void func_8022BDE0(u8 *a) {
    u32 count;
    u32 stride;
    u32 offset;
    s32 p;
    u32 i;
    u8 temp;
    do { temp = a[4];
    do { count = (u32)a[5] * (u32)temp;
    p = *(s32 *)(a + 0x0c);
    stride = (u32)a[4] << 2;
    func_80103480(D_8005979C, p, count << 2);
    offset = (count - a[4]) << 2;
    i = 0;
    if (count != 0) {
        do {
            do { func_80103480(p + (i << 2), D_8005979C + offset, stride); } while (0);
            i += a[4];
        } while (i < count);
    } } while (0); } while (0);
}
