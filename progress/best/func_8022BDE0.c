s32 func_80103480(s32, s32, u32);
extern s32 D_8005979C;

void func_8022BDE0(u8 *a) {
    u32 i = 0;
    u8 height = a[5];
    u8 width = a[4];
    u32 count = height * width;
    s32 p = *(s32 *)(a + 0xc);
    u32 stride = width << 2;
    u32 offset = count - width;

    func_80103480(D_8005979C, p, count << 2);
    offset <<= 2;
    if (count != 0) {
        do {
            u32 index = i << 2;
            func_80103480(p + index, (D_8005979C + offset) - index, stride);
            i += a[4];
        } while (i < count);
    }
}
