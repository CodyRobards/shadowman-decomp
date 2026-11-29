s32 func_802DE000(void *arg0) {
    u8 frame[72];
    s32 r;
    u8 *s0;
    s32 i;
    do { if (*(u8 *)((u8 *)arg0 + 0x65) != 0) {
        *(u8 *)((u8 *)arg0 + 0x65) = 0;
        r = func_802DED94(1);
        if (r != 0) return r;
    }
    r = func_80114D60(*(s32 *)((u8 *)arg0 + 4), *(s32 *)((u8 *)arg0 + 8), 1, (s32 *)frame);
    if (r != 0) return r;
    func_802DEC84((s32 *)frame, (u16 *)(frame + 0x50), (u16 *)(frame + 0x52));
    s0 = frame;
    if (*(u16 *)(frame + 0x2C) != *(u16 *)(frame + 0x50) || *(u16 *)(frame + 0x2E) != *(u16 *)(frame + 0x52)) {
        r = func_802DE618(arg0, s0);
        if (r == 0xA) {
            r = func_802DE330(arg0, s0, frame + 0x30);
            if (r != 0) return r;
            s0 = frame + 0x30;
        } else if (r != 0) {
            return r;
        } else {
            s0 = s0;
        }
    }
    if (!(*(u16 *)(s0 + 0x18) & 1)) {
        r = func_802DE330(arg0, s0, frame + 0x30);
        if (r != 0) return r;
        s0 = frame + 0x30;
        if (!(*(u16 *)(frame + 0x48) & 1)) return 0xB;
    }
    for (i = 0; i < 0x20; i++) {
        *(((u8 *)arg0 + i) + 0xC) = s0[i];
    }
    *(s32 *)((u8 *)arg0 + 0x4C) = s0[0x1B]; } while (0);
    *(s32 *)((u8 *)arg0 + 0x50) = 0x10;
    *(s32 *)((u8 *)arg0 + 0x54) = 8;
    *(u8 *)((u8 *)arg0 + 0x64) = s0[0x1A];
    *(s32 *)((u8 *)arg0 + 0x60) = (s32)((s0[0x1A] & 0xFF) * 2 + 3);
    *(s32 *)((u8 *)arg0 + 0x58) = (*(u8 *)((u8 *)arg0 + 0x64) + 1) * 8;
    *(s32 *)((u8 *)arg0 + 0x5C) = *(s32 *)((u8 *)arg0 + 0x58) + *(u8 *)((u8 *)arg0 + 0x64) * 8;
    r = func_80114D60(*(s32 *)((u8 *)arg0 + 4), *(s32 *)((u8 *)arg0 + 8), 7, (s32 *)((u8 *)arg0 + 0x2C));
    return r;
}
