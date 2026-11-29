extern void *D_8007AFF8;

s32 func_8010D988(void *arg0) {
    s32 var_v0;
    void *temp_a1;
    char *addr;

    temp_a1 = *(void **)((char *)D_8007AFF8 + 0x10C);
    addr = (char *)(*(s32 *)((char *)temp_a1 + 0x30) + (*(s16 *)((char *)temp_a1 + 4) * 0x38));

    if (*(s16 *)(addr + 0x2E) != 1) {
        var_v0 = 1;
        if (*(u16 *)((char *)temp_a1 + 0x1C) & 2) {
            return var_v0;
        }
        return 0;
    }
    var_v0 = 0;
    if (*(s8 *)((char *)arg0 + 0x64) == 0) {
        return var_v0;
    }
    return 1;
}
