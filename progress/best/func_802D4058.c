extern s32 D_800753E4;
extern u32 D_8007C2D0;
extern s32 jtbl_21ABC0[];
void *func_802D4058(void *arg0) {
    u32 temp_a0;
    D_8007C2D0 = *((u32 *)((char *)arg0 + 4));
    temp_a0 = *((u32 *)((char *)arg0 + 4));
    D_800753E4 = 4;
    if (!(temp_a0 < 5U)) {
    return (char *)arg0 + 0x20;
} else {
        return *(void **)((char *)jtbl_21ABC0 + temp_a0 * 4);
    }}
