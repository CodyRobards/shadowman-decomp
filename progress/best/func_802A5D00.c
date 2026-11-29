void func_802A5D00(void *arg0, void *arg1) {
    f32 x = *(f32 *)((u8 *)arg0);
    f32 y = *(f32 *)((u8 *)arg0 + 4);
    f32 z = *(f32 *)((u8 *)arg0 + 8);
    f32 r = x * x + y * y + z * z;
    f32 lim = *(f32 *)0x2162B0;
    f32 r2;
    f32 r3;
    if (r < lim) {
        f32 q = *(f32 *)0x2162B4;
        f32 zero = 0.0f;
        *(f32 *)((u8 *)arg1 + 0x20) = q;
        *(f32 *)((u8 *)arg1 + 0x10) = q;
        *(f32 *)arg1 = q;
        *(f32 *)((u8 *)arg1 + 0x1c) = zero;
        *(f32 *)((u8 *)arg1 + 0x18) = zero;
        *(f32 *)((u8 *)arg1 + 0x14) = zero;
        *(f32 *)((u8 *)arg1 + 0xc) = zero;
        *(f32 *)((u8 *)arg1 + 8) = zero;
        *(f32 *)((u8 *)arg1 + 4) = zero;
        return;
    }
    r = *(f32 *)0x2162B8 / __builtin_sqrtf(r);
    x *= r; y *= r; z *= r;
    r2 = x * x + z * z;
    if (r2 < lim) {
        f32 zero = 0.0f;
        *(f32 *)arg1 = lim;
        *(f32 *)((u8 *)arg1 + 0x14) = y;
        *(f32 *)((u8 *)arg1 + 0x1c) = -y;
        *(f32 *)((u8 *)arg1 + 0x20) = zero;
        *(f32 *)((u8 *)arg1 + 0x18) = zero;
        *(f32 *)((u8 *)arg1 + 0xc) = zero;
        *(f32 *)((u8 *)arg1 + 8) = zero;
        *(f32 *)((u8 *)arg1 + 4) = zero;
        return;
    }
    do { r3 = *(f32 *)0x2162B8 / __builtin_sqrtf(r2);
    *(s32 *)((u8 *)arg1 + 0xc) = 0;
    *(f32 *)((u8 *)arg1 + 8) = x;
    *(f32 *)((u8 *)arg1 + 0x14) = y;
    *(f32 *)((u8 *)arg1 + 0x20) = z;
    *(f32 *)arg1 = -z * r3;
    *(f32 *)((u8 *)arg1 + 0x18) = -x * r3;
    *(f32 *)((u8 *)arg1 + 4) = -y * x * r3;
    *(f32 *)((u8 *)arg1 + 0x10) = (x * x + z * z) * r3;
    *(f32 *)((u8 *)arg1 + 0x1c) = -y * z * r3; } while (0);
}
