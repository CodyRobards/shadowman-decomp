extern u32 gEntityPoolCount;
extern char *gEntityPool;

s32 find_free_entity_slot(void) {
    u32 i = 0;
    u32 n;
    char *p;
    s32 neg;
    if (gEntityPoolCount != 0) {
        neg = -1;
        n = gEntityPoolCount;
        p = gEntityPool;
        do {
            if (*(s16 *)p == neg) {
                return i;
            }
            i++;
            p += 0x5C;
        } while (i < n);
    }
    return -1;
}
