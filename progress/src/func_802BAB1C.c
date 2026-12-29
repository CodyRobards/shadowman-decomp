typedef struct { s32 x, y, z; } Words3;
extern Words3 gTransitionCenter;
extern f32 gTransitionDir;
void func_802BAB1C(void *arg0) {
    void *src;
    if ((u32)(*(u16 *)((char *)arg0 + 0x14) - 0x27) < 2U) {
        src = *(void **)((char *)arg0 + 8);
        *(Words3 *)&gTransitionCenter = *(Words3 *)((char *)src + 0x24);
        gTransitionDir = *(f32 *)0x217F50;
    }
}
