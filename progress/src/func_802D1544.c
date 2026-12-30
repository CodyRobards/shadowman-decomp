s8 stream_read_u8(s32);
extern u8 *gCurrentLevel;
extern s32 gLevelStream;

s32 func_802D1544(s32 arg0) {
    s32 i;
    s32 j;
    s32 total;

    total = arg0;
    i = 0;
    if (i < *(s16 *)(gCurrentLevel + 0x20)) {
        do {
            i++;
        } while (i < *(s16 *)(gCurrentLevel + 0x20));
    }
    i = 0;
    for (; i < *(s16 *)(gCurrentLevel + 0x20); i++) {

            j = 0;
            *(s32 *)(*(u8 **)(gCurrentLevel + 8) + i * 0x28 + 0x20) = total;
            while (j < (*(s16 *)(gCurrentLevel + 0x20) + 7) / 8) {
                *(s8 *)(*(u8 **)(*(u8 **)(gCurrentLevel + 8) + i * 0x28 + 0x20) + j) = stream_read_u8(gLevelStream);
                j++;
            }
            total += (*(s16 *)(gCurrentLevel + 0x20) + 7) / 8;
}
    return total;
}

