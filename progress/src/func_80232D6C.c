extern u8 *gRegionVisibleBits;

s32 func_80232D6C(s32 arg0) {
    if (gRegionVisibleBits == 0) {
        return 1;
    }
    return gRegionVisibleBits[arg0 >> 3] & (1 << (arg0 & 7));
}

