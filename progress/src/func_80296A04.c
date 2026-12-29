extern char gModelTable[];

s32 func_80296A04(s32 arg0) {
    char *p = gModelTable;
    return *(s32 *)(p + (arg0 * 0x10) + 4);
}

