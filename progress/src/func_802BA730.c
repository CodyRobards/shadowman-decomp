extern void func_8023DF7C(void *, void *, s32, s32, s32, s32);
extern s32 gInputHeld;
extern u32 D_800751A8;
extern u8 D_80075518[];
extern u8 gCamera[];
void func_802BA730(void) {
    if (D_800751A8 >= 3) {
        if ((gInputHeld & 0x68) == 0x28) {
            func_8023DF7C(gCamera, D_80075518, 0x33, 0x28, 0x28, 2);
        } else if (gInputHeld & 0x1000000) {
            func_8023DF7C(gCamera, D_80075518, 0x33, 0x28, 0x28, 2);
        }
    }
}
