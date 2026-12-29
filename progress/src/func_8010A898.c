extern s32 gUnderwater;

s32 func_8010A898(void) {
    if (gUnderwater != 0) {
        return -1;
    }
    return 0x1DB;
}
